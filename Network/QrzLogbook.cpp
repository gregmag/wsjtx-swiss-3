#include "QrzLogbook.hpp"

#include <algorithm>

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QSaveFile>
#include <QTextStream>
#include <QUrlQuery>

#include "logbook/AdifRecords.hpp"

#include "moc_QrzLogbook.cpp"

QrzLogbook::QrzLogbook (QNetworkAccessManager * network_manager, QObject * parent)
  : QObject {parent}
  , network_manager_ {network_manager}
  , endpoint_ {"https://logbook.qrz.com/api"}
{
}

void QrzLogbook::set_sent_path (QString const& path)
{
  sent_path_ = path;
  sent_.clear ();
  QFile file {path};
  if (!file.open (QIODevice::ReadOnly | QIODevice::Text)) return;
  QTextStream in {&file};
  while (!in.atEnd ())
    {
      auto line = in.readLine ().trimmed ();
      if (line.size () && !line.startsWith ('#')) sent_ << line;
    }
}

void QrzLogbook::save () const
{
  if (sent_path_.isEmpty ()) return;
  QDir {}.mkpath (QFileInfo {sent_path_}.absolutePath ());
  QSaveFile file {sent_path_};
  if (!file.open (QIODevice::WriteOnly | QIODevice::Text)) return;
  QTextStream out {&file};
  out << "# QSOs in the QRZ.com logbook: call|date|time|band|mode\n";
  auto keys = sent_.values ();
  std::sort (keys.begin (), keys.end ());
  for (auto const& key : keys) out << key << '\n';
  out.flush ();
  file.commit ();
}

QByteArray QrzLogbook::post_data (QString const& key, QByteArray const& adif_record)
{
  auto adif = adif_record.trimmed ();
  if (!adif.toLower ().endsWith ("<eor>")) adif += " <eor>";
  // percent encode everything, a '+' in a report must not become a space
  // the lengths in the record count characters: send them as UTF-8 text
  return "KEY=" + QUrl::toPercentEncoding (key) + "&ACTION=INSERT&ADIF=" + QUrl::toPercentEncoding (Adif::decode (adif));
}

auto QrzLogbook::parse_reply (QByteArray const& reply) -> Result
{
  QUrlQuery query {QString::fromUtf8 (reply.trimmed ())};
  auto const result = query.queryItemValue ("RESULT", QUrl::FullyDecoded).toUpper ();
  auto reason = query.queryItemValue ("REASON", QUrl::FullyDecoded);
  Result r {false, false, false, reason};
  if (result == "OK" || result == "REPLACE")
    {
      r.ok = true;
    }
  else if (result == "AUTH")
    {
      r.auth = true;
      if (r.message.isEmpty ()) r.message = "invalid API key, or no QRZ.com subscription for the API";
    }
  else if (reason.contains ("duplicate", Qt::CaseInsensitive))
    {
      r.duplicate = true;
    }
  else if (r.message.isEmpty ())
    {
      r.message = result.size () ? result : QString::fromUtf8 (reply.left (200));
    }
  return r;
}

void QrzLogbook::upload (QByteArray const& adif_record, QString const& qso_key)
{
  if (sent_.contains (qso_key)) return;
  for (auto const& item : queue_) if (item.key == qso_key) return;
  if (reply_ && current_.key == qso_key) return;
  queue_ << Item {adif_record, qso_key};
  if (!reply_) next ();
}

void QrzLogbook::next ()
{
  if (queue_.isEmpty ())
    {
      Q_EMIT idle ();
      return;
    }
  current_ = queue_.takeFirst ();
  if (key_.isEmpty ())
    {
      Q_EMIT uploaded (current_.key, false, tr ("no QRZ.com API key"));
      queue_.clear ();
      Q_EMIT idle ();
      return;
    }
  QNetworkRequest request {endpoint_};
  request.setHeader (QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");
  request.setRawHeader ("User-Agent", "WSJT-SWISS");
  reply_ = network_manager_->post (request, post_data (key_, current_.adif));
  connect (reply_.data (), &QNetworkReply::finished, this, &QrzLogbook::finished);
}

void QrzLogbook::finished ()
{
  if (!reply_) return;
  auto reply = reply_;
  reply_.clear ();
  reply->deleteLater ();
  if (reply->error () != QNetworkReply::NoError)
    {
      Q_EMIT uploaded (current_.key, false, reply->errorString ());
    }
  else
    {
      auto const r = parse_reply (reply->readAll ());
      if (r.ok || r.duplicate)
        {
          sent_ << current_.key;
          save ();
          Q_EMIT uploaded (current_.key, true, r.duplicate ? QStringLiteral ("duplicate") : QString {});
        }
      else
        {
          Q_EMIT uploaded (current_.key, false, r.message);
          if (r.auth) queue_.clear (); // no use going on
        }
    }
  next ();
}
