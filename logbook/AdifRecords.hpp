#ifndef ADIF_RECORDS_HPP_
#define ADIF_RECORDS_HPP_

#include <QByteArray>
#include <QList>
#include <QMap>
#include <QString>

//
// The QSOs of an ADIF file such as wsjtx_log.adi, for the log window
// and the QRZ.com upload. Only needs QtCore.
//
struct AdifRecord
{
  QMap<QString, QString> fields; // lower case field names
  QByteArray text;               // the record as in the file, without <eor>

  QString value (QString const& name) const {return fields.value (name.toLower ());}

  // identifies a QSO: call, date, time to the minute, band, mode
  QString key () const;
};

namespace Adif
{
  // the records of an ADIF file, oldest first; the header is skipped
  QList<AdifRecord> parse (QByteArray const& text);
  QList<AdifRecord> read_file (QString const& path, bool * ok = nullptr);
  // one record, e.g. as given to MainWindow::acceptQSO
  AdifRecord parse_record (QByteArray const& text);
  // WSJT-X writes Latin-1, other programs UTF-8
  QString decode (QByteArray const&);
  // an ADIF file with the given records
  QByteArray file (QList<AdifRecord> const&, QString const& program_id = "WSJT-SWISS");
}

#endif
