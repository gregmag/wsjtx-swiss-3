#ifndef QRZ_LOGBOOK_HPP_
#define QRZ_LOGBOOK_HPP_

#include <QByteArray>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QSet>
#include <QString>
#include <QUrl>
#include <QNetworkReply>

class QNetworkAccessManager;


//
// Upload of QSOs to the QRZ.com logbook through its API
// (https://logbook.qrz.com/api, ACTION=INSERT with the ADIF record).
//
// The API key is the one of the logbook (QRZ.com > My Logbook >
// Settings). QRZ.com allows the API only for logbooks whose owner has
// a subscription at the XML level or higher; without one, QSOs can be
// imported on the QRZ.com site from an ADIF file instead.
//
// QSOs are sent one after the other. The ones accepted, or already in
// the QRZ.com logbook (duplicate), are remembered in a file, so that
// they are not sent again.
//
class QrzLogbook final
  : public QObject
{
  Q_OBJECT

public:
  explicit QrzLogbook (QNetworkAccessManager *, QObject * parent = nullptr);

  void set_key (QString const& key) {key_ = key.trimmed ();}
  QString key () const {return key_;}
  void set_endpoint (QUrl const& url) {endpoint_ = url;} // for tests
  void set_sent_path (QString const& path);             // loads it

  // queue one ADIF record, with or without <eor>; key: see AdifRecord::key
  void upload (QByteArray const& adif_record, QString const& qso_key);
  int pending () const {return queue_.size () + (reply_ ? 1 : 0);}
  bool sent (QString const& qso_key) const {return sent_.contains (qso_key);}
  int sent_count () const {return sent_.size ();}

  struct Result
  {
    bool ok;          // inserted
    bool duplicate;   // already in the QRZ.com logbook
    bool auth;        // the key was refused
    QString message;
  };
  static Result parse_reply (QByteArray const&);
  static QByteArray post_data (QString const& key, QByteArray const& adif_record);

  // ok or duplicate: the QSO is in the QRZ.com logbook
  Q_SIGNAL void uploaded (QString const& qso_key, bool ok, QString const& message);
  Q_SIGNAL void idle ();

private:
  void next ();
  void finished ();
  void save () const;

  QNetworkAccessManager * network_manager_;
  QString key_;
  QUrl endpoint_;
  QString sent_path_;
  QSet<QString> sent_;
  struct Item
  {
    QByteArray adif;
    QString key;
  };
  QList<Item> queue_;
  Item current_;
  QPointer<QNetworkReply> reply_;
};

#endif
