#include <QtTest>
#include <QNetworkAccessManager>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QUrlQuery>

#include "logbook/AdifRecords.hpp"
#include "Network/QrzLogbook.hpp"

namespace
{
  // as written by WSJT-X to wsjtx_log.adi
  QByteArray const log_file =
    "WSJT-X ADIF Export<eoh>\n"
    "<call:5>F4GEY <gridsquare:4>JN18 <mode:3>FT8 <rst_sent:3>+05 <rst_rcvd:3>+13 "
    "<qso_date:8>20261212 <time_on:6>143330 <qso_date_off:8>20261212 <time_off:6>143545 "
    "<band:3>40m <freq:8>7.075503 <station_callsign:6>HB9GFV <my_gridsquare:6>JN36BO <eor>\n"
    "<call:6>HB9BBB <gridsquare:0> <mode:4>MFSK <submode:3>FT4 <rst_sent:0> <rst_rcvd:0> "
    "<qso_date:8>20261205 <time_on:6>100512 <band:3>80m <freq:8>3.581500 "
    "<stx_string:6>599 FR <srx_string:6>599 BE <name:6>Z\xfcrich <eor>\n"   // Latin-1, as WSJT-X writes
    "<call:5>DL1BM <name:7>Z\xc3\xbcrich <qso_date:8>20261212 <time_on:4>1450 <band:3>40m <mode:3>FT8 <eor>\n"; // UTF-8

  // a tiny HTTP server that answers every POST with the next reply
  class FakeQrz : public QObject
  {
  public:
    QTcpServer server;
    QList<QByteArray> replies;
    QList<QByteArray> bodies;

    FakeQrz ()
    {
      server.listen (QHostAddress::LocalHost);
      connect (&server, &QTcpServer::newConnection, this, [this] {
          auto socket = server.nextPendingConnection ();
          connect (socket, &QTcpSocket::readyRead, this, [this, socket] {
              auto data = socket->property ("buffer").toByteArray () + socket->readAll ();
              socket->setProperty ("buffer", data);
              auto header_end = data.indexOf ("\r\n\r\n");
              if (header_end < 0) return;
              auto headers = data.left (header_end).toLower ();
              auto pos = headers.indexOf ("content-length:");
              int length = pos < 0 ? 0 : headers.mid (pos + 15, headers.indexOf ('\r', pos) - pos - 15).trimmed ().toInt ();
              if (data.size () < header_end + 4 + length) return;
              bodies << data.mid (header_end + 4, length);
              auto reply = replies.isEmpty () ? QByteArray {"RESULT=OK&COUNT=1"} : replies.takeFirst ();
              socket->write ("HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: "
                             + QByteArray::number (reply.size ()) + "\r\nConnection: close\r\n\r\n" + reply);
              socket->disconnectFromHost ();
            });
        });
    }
    QUrl url () const {return QUrl {QString {"http://127.0.0.1:%1/api"}.arg (server.serverPort ())};}
  };
}

class TestQrzLogbook final : public QObject
{
  Q_OBJECT

private Q_SLOTS:
  void readsTheAdifLog ()
  {
    auto records = Adif::parse (log_file);
    QCOMPARE (records.size (), 3);
    QCOMPARE (records[0].value ("call"), QString {"F4GEY"});
    QCOMPARE (records[0].value ("RST_SENT"), QString {"+05"});
    QCOMPARE (records[0].key (), QString {"F4GEY|20261212|1433|40m|FT8"});
    QCOMPARE (records[1].value ("submode"), QString {"FT4"});
    QCOMPARE (records[1].value ("srx_string"), QString {"599 BE"});
    QCOMPARE (records[1].value ("name"), QString::fromUtf8 ("Z\xc3\xbcrich"));
    QCOMPARE (records[2].value ("name"), QString::fromUtf8 ("Z\xc3\xbcrich"));
    QVERIFY (records[0].text.startsWith ("<call:5>F4GEY"));
    QVERIFY (!records[0].text.contains ("<eor>"));
    // round trip through an export
    auto again = Adif::parse (Adif::file (records));
    QCOMPARE (again.size (), 3);
    QCOMPARE (again[1].key (), records[1].key ());
  }

  void readsOneRecord ()
  {
    auto record = Adif::parse_record ("<call:5>DK4AR <qso_date:8>20261214 <time_on:6>223630 <band:3>20m <mode:3>FT8");
    QCOMPARE (record.key (), QString {"DK4AR|20261214|2236|20m|FT8"});
  }

  void encodesThePost ()
  {
    auto data = QrzLogbook::post_data ("ABCD-0A0B", "<call:5>DK4AR <rst_sent:3>+05");
    QUrlQuery query {QString::fromLatin1 (data)};
    QCOMPARE (query.queryItemValue ("KEY", QUrl::FullyDecoded), QString {"ABCD-0A0B"});
    QCOMPARE (query.queryItemValue ("ACTION"), QString {"INSERT"});
    QVERIFY (data.contains ("%2B05"));  // not a space
    // a Latin-1 record goes out as UTF-8 text
    auto latin1 = QrzLogbook::post_data ("K", "<name:6>Z\xfcrich");
    QVERIFY (latin1.contains ("Z%C3%BCrich"));
    QCOMPARE (query.queryItemValue ("ADIF", QUrl::FullyDecoded), QString {"<call:5>DK4AR <rst_sent:3>+05 <eor>"});
  }

  void readsReplies ()
  {
    auto ok = QrzLogbook::parse_reply ("RESULT=OK&LOGID=130877825&COUNT=1");
    QVERIFY (ok.ok);
    auto dupe = QrzLogbook::parse_reply ("RESULT=FAIL&REASON=Unable to add QSO to database: duplicate&EXTENDED=");
    QVERIFY (!dupe.ok);
    QVERIFY (dupe.duplicate);
    auto auth = QrzLogbook::parse_reply ("RESULT=AUTH&REASON=invalid api key");
    QVERIFY (auth.auth);
    auto fail = QrzLogbook::parse_reply ("RESULT=FAIL&REASON=missing call");
    QVERIFY (!fail.ok && !fail.duplicate && !fail.auth);
    QCOMPARE (fail.message, QString {"missing call"});
  }

  void uploadsAndRemembers ()
  {
    QTemporaryDir dir;
    FakeQrz fake;
    fake.replies << "RESULT=OK&COUNT=1"
                 << "RESULT=FAIL&REASON=Unable to add QSO to database: duplicate"
                 << "RESULT=FAIL&REASON=bad band";
    QNetworkAccessManager network;
    auto records = Adif::parse (log_file);
    records << Adif::parse_record ("<call:5>DK4AR <qso_date:8>20261214 <time_on:6>223630 <band:3>20m <mode:3>FT8");
    QList<QPair<QString, bool>> results;
    {
      QrzLogbook qrz {&network};
      qrz.set_endpoint (fake.url ());
      qrz.set_key ("TEST-KEY");
      qrz.set_sent_path (dir.filePath ("qrz_uploaded.txt"));
      connect (&qrz, &QrzLogbook::uploaded, [&results] (QString const& key, bool ok, QString const&) {
          results << qMakePair (key, ok);
        });
      QSignalSpy idle {&qrz, &QrzLogbook::idle};
      for (auto const& r : records) qrz.upload (r.text, r.key ());
      qrz.upload (records[0].text, records[0].key ()); // queued twice: once
      QVERIFY (idle.wait (5000) || idle.count ());
      QCOMPARE (results.size (), 4);
      QVERIFY (results[0].second);
      QVERIFY (results[1].second);       // duplicate counts as there
      QVERIFY (!results[2].second);
      QCOMPARE (qrz.sent_count (), 3);
      QCOMPARE (fake.bodies.size (), 4);
      QVERIFY (fake.bodies[0].contains ("KEY=TEST-KEY"));
    }
    // remembered for next time, not sent again
    QrzLogbook again {&network};
    again.set_sent_path (dir.filePath ("qrz_uploaded.txt"));
    QVERIFY (again.sent (records[0].key ()));
    QVERIFY (again.sent (records[1].key ()));
    QVERIFY (!again.sent (records[2].key ()));
    QVERIFY (again.sent (records[3].key ()));   // the 4th got the default OK
  }

  void needsAKey ()
  {
    QNetworkAccessManager network;
    QrzLogbook qrz {&network};
    QString message;
    bool ok {true};
    connect (&qrz, &QrzLogbook::uploaded, [&] (QString const&, bool o, QString const& m) {ok = o; message = m;});
    qrz.upload ("<call:5>DK4AR", "DK4AR||||");
    QVERIFY (!ok);
    QVERIFY (message.size ());
  }
};

QTEST_GUILESS_MAIN (TestQrzLogbook)
#include "test_qrz_logbook.moc"
