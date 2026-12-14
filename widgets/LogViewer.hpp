#ifndef LOG_VIEWER_HPP_
#define LOG_VIEWER_HPP_

#include <QDialog>
#include <QList>
#include <QString>

#include "logbook/AdifRecords.hpp"

class QLabel;
class QLineEdit;
class QPushButton;
class QSettings;
class QSortFilterProxyModel;
class QStandardItemModel;
class QTableView;
class QrzLogbook;

//
// The QSOs of the ADIF log (wsjtx_log.adi), newest first, with a search
// over all columns; export of the selected or shown QSOs to an ADIF
// file (e.g. for an import on QRZ.com) and upload to the QRZ.com
// logbook with its API key.
//
class LogViewer final
  : public QDialog
{
  Q_OBJECT

public:
  LogViewer (QString const& adif_path, QrzLogbook * qrz, QSettings * settings, QWidget * parent = nullptr);

  Q_SLOT void reload ();

private:
  QList<AdifRecord> chosen () const; // selected rows, or all shown
  void export_adif ();
  void send_to_qrz ();
  void qrz_settings ();
  void update_status ();

  QString adif_path_;
  QrzLogbook * qrz_;
  QSettings * settings_;
  QList<AdifRecord> records_;
  QStandardItemModel * model_;
  QSortFilterProxyModel * proxy_;
  QTableView * view_;
  QLineEdit * search_;
  QLabel * status_;
  QPushButton * send_button_;
  int qrz_column_;
};

#endif
