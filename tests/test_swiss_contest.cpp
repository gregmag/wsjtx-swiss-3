#include <QtTest>
#include <QTemporaryDir>

#include "logbook/SwissContest.hpp"

namespace
{
  QDateTime utc (QString const& iso)
  {
    auto t = QDateTime::fromString (iso, Qt::ISODate);
    t.setTimeSpec (Qt::UTC);
    return t;
  }

  QDate const day1 {2026, 12, 5};
  QDate const day2 {2026, 12, 12};
}

class TestSwissContest final : public QObject
{
  Q_OBJECT

private Q_SLOTS:
  void parsesExchanges_data ()
  {
    QTest::addColumn<QString> ("decoded");
    QTest::addColumn<bool> ("ok");
    QTest::addColumn<QString> ("sender");
    QTest::addColumn<QString> ("canton");

    QTest::newRow ("FT4 line") << "100015 -12  0.1 1234 +  HB9AAA HB9BBB 1A BE" << true << "HB9BBB" << "BE";
    QTest::newRow ("FT8 line") << "100015 -12  0.1 1234 ~  HB9AAA HB9BBB 1A BE" << true << "HB9BBB" << "BE";
    QTest::newRow ("R") << "1000  -3  0.2  850 ~  HB9AAA HB9BBB R 1A FR" << true << "HB9BBB" << "FR";
    QTest::newRow ("two digits") << "HB9AAA HB9BBB 12A ZH" << true << "HB9BBB" << "ZH";
    QTest::newRow ("two digits R") << "HB9AAA HB9BBB R 12A ZH" << true << "HB9BBB" << "ZH";
    QTest::newRow ("portable") << "HB9AAA HB9BBB/P 1A GR" << true << "HB9BBB/P" << "GR";
    QTest::newRow ("hashed") << "HB9AAA <HB3XYZ> 1A TI" << true << "HB3XYZ" << "TI";
    QTest::newRow ("appended info") << QString {"HB9AAA HB9BBB 1A VS"} + QChar::Nbsp + " Switzerland" << true << "HB9BBB" << "VS";
    QTest::newRow ("AP decode") << "100015 -20  0.1 1234 +  HB9AAA HB9BBB 1A BE a2" << false << "" << "";
    QTest::newRow ("low confidence") << "HB9AAA HB9BBB 1A BE ?" << false << "" << "";
    QTest::newRow ("unknown hash") << "HB9AAA <...> 1A BE" << false << "" << "";
    QTest::newRow ("not a canton") << "W1AW K1ABC 1A WI" << false << "" << "";
    QTest::newRow ("ARRL section") << "W1AW K1ABC 1A EMA" << false << "" << "";
    QTest::newRow ("CQ") << "CQ XMAS HB9AAA JN47" << false << "" << "";
    QTest::newRow ("report") << "HB9AAA HB9BBB -12" << false << "" << "";
    QTest::newRow ("RR73") << "HB9AAA HB9BBB RR73" << false << "" << "";
  }

  void parsesExchanges ()
  {
    QFETCH (QString, decoded);
    QFETCH (bool, ok);
    QFETCH (QString, sender);
    QFETCH (QString, canton);
    QString s;
    QString c;
    QCOMPARE (SwissContest::parse_exchange (decoded, &s, &c), ok);
    if (ok)
      {
        QCOMPARE (s, sender);
        QCOMPARE (c, canton);
      }
  }

  void readsCantonOfLoggedExchange ()
  {
    QCOMPARE (SwissContest::canton_of_exchange ("599 BE"), QString {"BE"});
    QCOMPARE (SwissContest::canton_of_exchange (" 599  zh "), QString {"ZH"});
    QCOMPARE (SwissContest::canton_of_exchange ("1A GE"), QString {"GE"});
    QCOMPARE (SwissContest::canton_of_exchange ("599"), QString {});
    QCOMPARE (SwissContest::canton_of_exchange ("1A EMA"), QString {});
    QCOMPARE (SwissContest::cantons ().size (), 26);
  }

  // USKA §2.3: one QSO per station and band, FT4 or FT8
  void dupeIsPerBandWhateverTheMode ()
  {
    SwissContest swiss;
    swiss.set_worked ({{"80m", "HB9BBB", "BE", utc ("2026-12-05T10:05:00")}});
    QVERIFY (swiss.dupe ("HB9BBB", "80m", day1));
    QVERIFY (swiss.dupe ("hb9bbb", "80m", day1));
    QVERIFY (swiss.dupe ("<HB9BBB>", "80m", day1));
    QVERIFY (!swiss.dupe ("HB9BBB", "40m", day1));
    QVERIFY (!swiss.dupe ("HB9CCC", "80m", day1));
  }

  // USKA §2.7: the two digital days are separate contests
  void eachContestDayStandsAlone ()
  {
    SwissContest swiss;
    swiss.set_worked ({{"80m", "HB9BBB", "BE", utc ("2026-12-05T10:05:00")}});
    QVERIFY (swiss.dupe ("HB9BBB", "80m", day1));
    QVERIFY (!swiss.dupe ("HB9BBB", "80m", day2));
    QVERIFY (swiss.canton_worked ("BE", "80m", day1));
    QVERIFY (!swiss.canton_worked ("BE", "80m", day2));
    QCOMPARE (swiss.qsos (day1), 1);
    QCOMPARE (swiss.qsos (day2), 0);
  }

  // USKA §2.6: multiplier is the canton per band
  void ratesTheNextQso ()
  {
    SwissContest swiss;
    swiss.learn ("HB9CCC", "BE", utc ("2026-12-05T10:01:00"));
    swiss.learn ("HB9DDD", "FR", utc ("2026-12-05T10:02:00"));
    swiss.set_worked ({{"80m", "HB9BBB", "BE", utc ("2026-12-05T10:05:00")}});

    QCOMPARE (swiss.status ("HB9BBB", "80m", day1), SwissContest::Status::Dupe);
    QCOMPARE (swiss.status ("HB9CCC", "80m", day1), SwissContest::Status::NewCall);
    QCOMPARE (swiss.status ("HB9DDD", "80m", day1), SwissContest::Status::NewMultiplier);
    QCOMPARE (swiss.status ("HB9EEE", "80m", day1), SwissContest::Status::UnknownCanton);
    // the same stations are new again on 40 m
    QCOMPARE (swiss.status ("HB9BBB", "40m", day1), SwissContest::Status::NewMultiplier);
    QCOMPARE (swiss.status ("HB9CCC", "40m", day1), SwissContest::Status::NewMultiplier);

    QCOMPARE (swiss.cantons_worked ("80m", day1), QStringList {"BE"});
    QCOMPARE (swiss.cantons_missing ("80m", day1).size (), 25);
    QVERIFY (!swiss.cantons_missing ("80m", day1).contains ("BE"));
  }

  void learnsFromTheContestLog ()
  {
    SwissContest swiss;
    swiss.set_worked ({{"40m", "HB9BBB", "SG", utc ("2026-12-05T10:05:00")}});
    QCOMPARE (swiss.canton ("HB9BBB"), QString {"SG"});
  }

  void newerNewsWins ()
  {
    SwissContest swiss;
    swiss.learn ("HB9BBB", "BE", utc ("2026-12-05T10:00:00"));
    swiss.learn ("HB9BBB", "FR", utc ("2025-12-06T10:00:00")); // last year
    QCOMPARE (swiss.canton ("HB9BBB"), QString {"BE"});
    swiss.learn ("HB9BBB", "VS", utc ("2026-12-12T10:00:00")); // moved
    QCOMPARE (swiss.canton ("HB9BBB"), QString {"VS"});
    swiss.learn ("HB9BBB", "XX", utc ("2026-12-12T10:30:00")); // not a canton
    QCOMPARE (swiss.canton ("HB9BBB"), QString {"VS"});
  }

  void knownCallsSkipDupesNewestFirst ()
  {
    SwissContest swiss;
    swiss.learn ("HB9AAA", "ZH", utc ("2026-12-05T10:01:00"));
    swiss.learn ("HB9BBB", "ZH", utc ("2026-12-05T10:20:00"));
    swiss.learn ("HB9CCC", "ZH", utc ("2026-12-05T10:10:00"));
    swiss.learn ("HB9DDD", "BE", utc ("2026-12-05T10:30:00"));
    swiss.set_worked ({{"40m", "HB9CCC", "ZH", utc ("2026-12-05T10:11:00")}});
    QCOMPARE (swiss.known_calls ("ZH", "40m", 6, day1), (QStringList {"HB9BBB", "HB9AAA"}));
    QCOMPARE (swiss.known_calls ("ZH", "80m", 2, day1), (QStringList {"HB9BBB", "HB9CCC"}));
  }

  void parityOfDecodeTime ()
  {
    // FT8: 15 s periods
    QCOMPARE (SwissContest::parity_of_time (36000, 15.), 0);
    QCOMPARE (SwissContest::parity_of_time (36015, 15.), 1);
    QCOMPARE (SwissContest::parity_of_time (36030, 15.), 0);
    QCOMPARE (SwissContest::parity_of_time (36045, 15.), 1);
    // FT4: 7.5 s periods, decode times truncated to seconds
    QCOMPARE (SwissContest::parity_of_time (36000, 7.5), 0);
    QCOMPARE (SwissContest::parity_of_time (36007, 7.5), 1);
    QCOMPARE (SwissContest::parity_of_time (36008, 7.5), 1);
    QCOMPARE (SwissContest::parity_of_time (36015, 7.5), 0);
    QCOMPARE (SwissContest::parity_of_time (36022, 7.5), 1);
    QCOMPARE (SwissContest::parity_of_time (36023, 7.5), 1);
  }

  void parityIsForgottenAfterFiveMinutes ()
  {
    SwissContest swiss;
    swiss.heard ("HB9BBB", 1, true, utc ("2026-12-05T10:00:00"));
    QCOMPARE (swiss.parity ("HB9BBB", utc ("2026-12-05T10:04:00")), 1);
    QCOMPARE (swiss.parity ("HB9BBB", utc ("2026-12-05T10:06:00")), -1);
    QCOMPARE (swiss.parity ("HB9CCC", utc ("2026-12-05T10:04:00")), -1);
    swiss.heard ("HB9BBB", 0, false, utc ("2026-12-05T10:05:00")); // now in S&P
    QCOMPARE (swiss.parity ("HB9BBB", utc ("2026-12-05T10:06:00")), 0);
  }

  void suggestsTheParityWithMoreToGain ()
  {
    SwissContest swiss;
    swiss.learn ("HB9AAA", "BE", utc ("2026-12-05T10:00:00"));
    swiss.learn ("HB9BBB", "FR", utc ("2026-12-05T10:00:00"));
    swiss.learn ("HB9CCC", "VS", utc ("2026-12-05T10:00:00"));
    swiss.learn ("HB9DDD", "ZH", utc ("2026-12-05T10:00:00"));
    swiss.set_worked ({{"80m", "HB9DDD", "ZH", utc ("2026-12-05T10:01:00")}});
    auto const now = utc ("2026-12-05T10:10:00");
    // CQs in the even periods: two new multipliers, one dupe
    swiss.heard ("HB9AAA", 0, true, utc ("2026-12-05T10:09:00"));
    swiss.heard ("HB9BBB", 0, true, utc ("2026-12-05T10:09:00"));
    swiss.heard ("HB9DDD", 0, true, utc ("2026-12-05T10:09:00"));
    // odd periods: one new multiplier, and one station only answering
    swiss.heard ("HB9CCC", 1, true, utc ("2026-12-05T10:09:30"));
    swiss.heard ("HB9EEE", 1, false, utc ("2026-12-05T10:09:30"));

    auto even = swiss.parity_load (0, "80m", now);
    QCOMPARE (even.cq_stations, 2);
    QCOMPARE (even.new_multipliers, 2);
    QCOMPARE (even.value, 4);
    auto odd = swiss.parity_load (1, "80m", now);
    QCOMPARE (odd.cq_stations, 1);
    QCOMPARE (odd.value, 2);

    // calling CQ in the even periods: the even CQers cannot hear us
    QVERIFY (swiss.suggest_parity_flip (0, "80m", now));
    QVERIFY (!swiss.suggest_parity_flip (1, "80m", now));
    // too old to count
    QVERIFY (!swiss.suggest_parity_flip (0, "80m", utc ("2026-12-05T10:20:00")));
  }

  void keepsTheBookInAFile ()
  {
    QTemporaryDir dir;
    QVERIFY (dir.isValid ());
    auto path = dir.filePath ("swiss_cantons.txt");
    {
      SwissContest swiss;
      swiss.set_book_path (path);
      QVERIFY (swiss.learn_from_decode ("HB9AAA HB9BBB R 1A GE", utc ("2026-12-05T10:01:00")));
      swiss.learn ("hb3xyz", "TI", utc ("2026-12-05T10:02:00"));
    }                           // saved when destroyed
    SwissContest swiss;
    swiss.set_book_path (path);
    QCOMPARE (swiss.book_size (), 2);
    QCOMPARE (swiss.canton ("HB9BBB"), QString {"GE"});
    QCOMPARE (swiss.canton ("HB3XYZ"), QString {"TI"});

    QFile file {path};
    QVERIFY (file.open (QIODevice::ReadOnly | QIODevice::Text));
    auto text = QString::fromUtf8 (file.readAll ());
    QVERIFY (text.startsWith ("#"));
    QVERIFY (text.contains ("HB9BBB GE 2026-12-05T10:01:00Z"));
  }
};

QTEST_GUILESS_MAIN (TestSwissContest)
#include "test_swiss_contest.moc"
