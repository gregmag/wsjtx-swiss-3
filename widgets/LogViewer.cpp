#include "LogViewer.hpp"

#include <algorithm>

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSaveFile>
#include <QSettings>
#include <QSortFilterProxyModel>
#include <QStandardItemModel>
#include <QTableView>
#include <QVBoxLayout>

#include "Network/QrzLogbook.hpp"
#include "widgets/SwissLanguage.hpp"

#include "moc_LogViewer.cpp"

namespace
{
  QString const qrz_key_setting {"QRZLogbookKey"};
  QString const qrz_auto_setting {"QRZAutoUpload"};
  int constexpr record_role {Qt::UserRole + 1};
  int constexpr sort_role {Qt::UserRole + 2};

  QString date_text (QString const& adif_date)
  {
    if (adif_date.size () != 8) return adif_date;
    return adif_date.left (4) + '-' + adif_date.mid (4, 2) + '-' + adif_date.mid (6, 2);
  }

  QString time_text (QString const& adif_time)
  {
    if (adif_time.size () < 4) return adif_time;
    return adif_time.left (2) + ':' + adif_time.mid (2, 2);
  }
}

LogViewer::LogViewer (QString const& adif_path, QrzLogbook * qrz, QSettings * settings, QWidget * parent)
  : QDialog {parent, Qt::Window}
  , adif_path_ {adif_path}
  , qrz_ {qrz}
  , settings_ {settings}
  , model_ {new QStandardItemModel {this}}
  , proxy_ {new QSortFilterProxyModel {this}}
  , view_ {new QTableView}
  , search_ {new QLineEdit}
  , status_ {new QLabel}
  , send_button_ {new QPushButton {swiss::t ("Send to QRZ.com")}}
  , qrz_column_ {10}
{
  setAttribute (Qt::WA_DeleteOnClose);
  setWindowTitle (swiss::t ("QSO log"));

  model_->setHorizontalHeaderLabels ({
      swiss::t ("Date"), "UTC", swiss::t ("Call"), "Band", "Mode", "MHz"
        , swiss::t ("Sent"), swiss::t ("Rcvd"), swiss::t ("Grid"), swiss::t ("Name"), "QRZ"});
  proxy_->setSourceModel (model_);
  proxy_->setFilterCaseSensitivity (Qt::CaseInsensitive);
  proxy_->setFilterKeyColumn (-1);
  proxy_->setSortRole (sort_role);
  view_->setModel (proxy_);
  view_->setSortingEnabled (true);
  view_->setSelectionBehavior (QAbstractItemView::SelectRows);
  view_->setSelectionMode (QAbstractItemView::ExtendedSelection);
  view_->setEditTriggers (QAbstractItemView::NoEditTriggers);
  view_->verticalHeader ()->hide ();
  view_->setAlternatingRowColors (true);

  search_->setPlaceholderText (swiss::t ("Search: call, date, band, mode, grid ..."));
  search_->setClearButtonEnabled (true);
  connect (search_, &QLineEdit::textChanged, proxy_, &QSortFilterProxyModel::setFilterFixedString);
  connect (search_, &QLineEdit::textChanged, this, &LogViewer::update_status);

  auto reload_button = new QPushButton {swiss::t ("Reload")};
  auto export_button = new QPushButton {swiss::t ("Export ADIF ...")};
  auto settings_button = new QPushButton {swiss::t ("QRZ.com settings ...")};
  auto close_button = new QPushButton {swiss::t ("Close")};
  connect (reload_button, &QPushButton::clicked, this, &LogViewer::reload);
  connect (export_button, &QPushButton::clicked, this, &LogViewer::export_adif);
  connect (send_button_, &QPushButton::clicked, this, &LogViewer::send_to_qrz);
  connect (settings_button, &QPushButton::clicked, this, &LogViewer::qrz_settings);
  connect (close_button, &QPushButton::clicked, this, &QDialog::close);
  export_button->setToolTip (swiss::t ("The selected QSOs, or all QSOs shown. "
                                       "Without a QRZ.com subscription, import this file on QRZ.com "
                                       "(My Logbook > Settings > Import)."));
  send_button_->setToolTip (swiss::t ("The selected QSOs, or all QSOs shown, not yet in the QRZ.com logbook. "
                                      "Needs the API key of the logbook and a QRZ.com subscription at the XML level or higher."));

  auto buttons = new QHBoxLayout;
  buttons->addWidget (reload_button);
  buttons->addWidget (export_button);
  buttons->addWidget (send_button_);
  buttons->addWidget (settings_button);
  buttons->addStretch ();
  buttons->addWidget (close_button);

  auto layout = new QVBoxLayout {this};
  layout->addWidget (search_);
  layout->addWidget (view_);
  layout->addWidget (status_);
  layout->addLayout (buttons);
  resize (980, 600);

  if (qrz_)
    {
      connect (qrz_, &QrzLogbook::uploaded, this, [this] (QString const& key, bool ok, QString const& message) {
          for (int row = 0; row < model_->rowCount (); ++row)
            {
              auto item = model_->item (row, qrz_column_);
              if (item->data (record_role).toString () == key)
                {
                  item->setText (ok ? QString {"✓"} : QString {"!"});
                  item->setToolTip (message);
                }
            }
          if (!ok) status_->setText (swiss::t ("QRZ.com: %1").arg (message));
          else update_status ();
        });
      connect (qrz_, &QrzLogbook::idle, this, &LogViewer::update_status);
    }
  reload ();
}

void LogViewer::reload ()
{
  bool ok {false};
  records_ = Adif::read_file (adif_path_, &ok);
  std::stable_sort (records_.begin (), records_.end (), [] (AdifRecord const& a, AdifRecord const& b) {
      return a.value ("qso_date") + a.value ("time_on") > b.value ("qso_date") + b.value ("time_on");
    });
  model_->removeRows (0, model_->rowCount ());
  for (int i = 0; i < records_.size (); ++i)
    {
      auto const& r = records_[i];
      QList<QStandardItem *> row;
      auto add = [&row, i] (QString const& text) {
        auto item = new QStandardItem {text};
        item->setData (i, record_role - 1); // index, for chosen ()
        item->setData (text, sort_role);
        row << item;
      };
      add (date_text (r.value ("qso_date")));
      add (time_text (r.value ("time_on")));
      add (r.value ("call"));
      add (r.value ("band"));
      add (r.value ("submode").size () ? r.value ("submode") : r.value ("mode"));
      add (r.value ("freq"));
      add (r.value ("rst_sent").size () ? r.value ("rst_sent") : r.value ("stx_string"));
      add (r.value ("rst_rcvd").size () ? r.value ("rst_rcvd") : r.value ("srx_string"));
      add (r.value ("gridsquare"));
      add (r.value ("name"));
      add (qrz_ && qrz_->sent (r.key ()) ? QString {"✓"} : QString {});
      row.last ()->setData (r.key (), record_role);
      // date and time together: the order of the log
      row.first ()->setData (r.value ("qso_date") + r.value ("time_on"), sort_role);
      model_->appendRow (row);
    }
  view_->sortByColumn (0, Qt::DescendingOrder);
  view_->resizeColumnsToContents ();
  if (!ok) status_->setText (swiss::t ("Cannot read %1").arg (adif_path_));
  else update_status ();
}

QList<AdifRecord> LogViewer::chosen () const
{
  QList<int> rows;
  auto selected = view_->selectionModel ()->selectedRows ();
  if (selected.size ())
    {
      for (auto const& index : selected) rows << index.row ();
    }
  else
    {
      for (int row = 0; row < proxy_->rowCount (); ++row) rows << row;
    }
  QList<AdifRecord> result;
  for (int row : rows)
    {
      auto source = proxy_->mapToSource (proxy_->index (row, 0));
      int i = model_->item (source.row (), 0)->data (record_role - 1).toInt ();
      if (i >= 0 && i < records_.size ()) result << records_[i];
    }
  // oldest first, as in a log
  std::reverse (result.begin (), result.end ());
  return result;
}

void LogViewer::export_adif ()
{
  auto records = chosen ();
  if (records.isEmpty ()) return;
  auto path = QFileDialog::getSaveFileName (this, swiss::t ("Export ADIF ...")
                                            , QFileInfo {adif_path_}.absolutePath () + "/wsjtx-export.adi"
                                            , "ADIF (*.adi *.adif)");
  if (path.isEmpty ()) return;
  QSaveFile file {path};
  if (!file.open (QIODevice::WriteOnly) || file.write (Adif::file (records)) < 0 || !file.commit ())
    {
      QMessageBox::warning (this, windowTitle (), swiss::t ("Cannot write %1").arg (path));
      return;
    }
  status_->setText (swiss::t ("%1 QSOs exported to %2").arg (records.size ()).arg (path));
}

void LogViewer::send_to_qrz ()
{
  if (!qrz_) return;
  if (qrz_->key ().isEmpty ())
    {
      qrz_settings ();
      if (qrz_->key ().isEmpty ()) return;
    }
  QList<AdifRecord> to_send;
  for (auto const& record : chosen ())
    {
      if (!qrz_->sent (record.key ())) to_send << record;
    }
  if (to_send.isEmpty ())
    {
      status_->setText (swiss::t ("These QSOs are already in the QRZ.com logbook."));
      return;
    }
  if (QMessageBox::Yes != QMessageBox::question (this, windowTitle ()
                                                 , swiss::t ("Send %1 QSOs to the QRZ.com logbook?").arg (to_send.size ())))
    {
      return;
    }
  for (auto const& record : to_send) qrz_->upload (record.text, record.key ());
  update_status ();
}

void LogViewer::qrz_settings ()
{
  QDialog dialog {this};
  dialog.setWindowTitle (swiss::t ("QRZ.com settings ..."));
  auto key = new QLineEdit {settings_->value (qrz_key_setting).toString ()};
  key->setEchoMode (QLineEdit::PasswordEchoOnEdit);
  key->setPlaceholderText ("XXXX-XXXX-XXXX-XXXX");
  auto automatic = new QCheckBox {swiss::t ("Send every logged QSO automatically")};
  automatic->setChecked (settings_->value (qrz_auto_setting, false).toBool ());
  auto note = new QLabel {swiss::t ("The API key of your logbook is on QRZ.com under My Logbook > Settings. "
                                    "QRZ.com allows the API only with a subscription at the XML level or higher; "
                                    "without one, use Export ADIF and import the file on QRZ.com.")};
  note->setWordWrap (true);
  auto box = new QDialogButtonBox {QDialogButtonBox::Ok | QDialogButtonBox::Cancel};
  connect (box, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
  connect (box, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
  auto layout = new QVBoxLayout {&dialog};
  layout->addWidget (new QLabel {swiss::t ("QRZ.com logbook API key")});
  layout->addWidget (key);
  layout->addWidget (automatic);
  layout->addWidget (note);
  layout->addWidget (box);
  dialog.resize (460, dialog.sizeHint ().height ());
  if (QDialog::Accepted != dialog.exec ()) return;
  settings_->setValue (qrz_key_setting, key->text ().trimmed ());
  settings_->setValue (qrz_auto_setting, automatic->isChecked ());
  if (qrz_) qrz_->set_key (key->text ());
}

void LogViewer::update_status ()
{
  int sent {0};
  for (int row = 0; row < proxy_->rowCount (); ++row)
    {
      if (proxy_->index (row, qrz_column_).data ().toString ().size ()
          && proxy_->index (row, qrz_column_).data ().toString () != "!") ++sent;
    }
  auto text = swiss::t ("%1 QSOs shown of %2, %3 in the QRZ.com logbook")
    .arg (proxy_->rowCount ()).arg (records_.size ()).arg (sent);
  if (qrz_ && qrz_->pending ()) text += " – " + swiss::t ("sending %1 ...").arg (qrz_->pending ());
  status_->setText (text);
}
