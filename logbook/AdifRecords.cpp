#include "AdifRecords.hpp"

#include <QFile>
#include <QStringList>

QString AdifRecord::key () const
{
  return QStringList {
    value ("call").toUpper (),
    value ("qso_date"),
    value ("time_on").left (4),
    value ("band").toLower (),
    value ("mode").toUpper ()}.join ('|');
}

namespace
{
  // fields of one record or of the whole text: <name:length[:type]>value
  // ... up to <eor>; returns the position after <eor>, or -1 at the end
  int read_record (QByteArray const& text, int pos, AdifRecord * record)
  {
    int const n = text.size ();
    int start = -1;
    while (pos < n)
      {
        int lt = text.indexOf ('<', pos);
        if (lt < 0) break;
        int gt = text.indexOf ('>', lt);
        if (gt < 0) break;
        auto tag = text.mid (lt + 1, gt - lt - 1);
        auto lower = tag.toLower ();
        if (lower == "eor")
          {
            if (record && start >= 0) record->text = text.mid (start, lt - start).trimmed ();
            return gt + 1;
          }
        if (lower == "eoh")         // the header ends: start again
          {
            if (record) *record = AdifRecord {};
            start = -1;
            pos = gt + 1;
            continue;
          }
        auto parts = tag.split (':');
        if (parts.size () >= 2)
          {
            bool ok {false};
            int length = parts[1].toInt (&ok);
            if (ok && length >= 0)
              {
                if (start < 0) start = lt;
                if (record) record->fields[QString::fromLatin1 (parts[0]).toLower ()]
                              = Adif::decode (text.mid (gt + 1, length));
                pos = gt + 1 + length;
                continue;
              }
          }
        pos = gt + 1;
      }
    if (record && start >= 0) record->text = text.mid (start).trimmed ();
    return -1;
  }
}

namespace Adif
{
  QString decode (QByteArray const& bytes)
  {
    auto text = QString::fromUtf8 (bytes);
    if (text.contains (QChar::ReplacementCharacter)) text = QString::fromLatin1 (bytes);
    return text;
  }

  QList<AdifRecord> parse (QByteArray const& text)
  {
    QList<AdifRecord> records;
    int pos = 0;
    // a header is text before <eoh>, unless the file starts with a field
    auto const eoh = text.toLower ().indexOf ("<eoh>");
    if (eoh >= 0) pos = eoh + 5;
    while (pos >= 0 && pos < text.size ())
      {
        AdifRecord record;
        pos = read_record (text, pos, &record);
        if (record.fields.size ()) records << record;
      }
    return records;
  }

  QList<AdifRecord> read_file (QString const& path, bool * ok)
  {
    QFile file {path};
    bool const opened = file.open (QIODevice::ReadOnly);
    if (ok) *ok = opened;
    if (!opened) return {};
    return parse (file.readAll ());
  }

  AdifRecord parse_record (QByteArray const& text)
  {
    AdifRecord record;
    read_record (text, 0, &record);
    return record;
  }

  QByteArray file (QList<AdifRecord> const& records, QString const& program_id)
  {
    QByteArray out;
    out += "ADIF export\n<adif_ver:5>3.1.4\n<programid:" + QByteArray::number (program_id.toUtf8 ().size ())
      + ">" + program_id.toUtf8 () + "\n<eoh>\n";
    for (auto const& record : records)
      {
        out += record.text + " <eor>\n";
      }
    return out;
  }
}
