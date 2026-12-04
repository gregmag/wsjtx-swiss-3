#ifndef SWISS_CONTEST_HPP_
#define SWISS_CONTEST_HPP_

#include <QObject>
#include <QDate>
#include <QDateTime>
#include <QHash>
#include <QList>
#include <QString>
#include <QStringList>
#include <QTimer>

//
// What WSJT-SWISS knows about the Swiss XMAS Contest while it runs.
//
// USKA rules (Weihnachtswettbewerb, May 2026 edition):
//  - one QSO per station and band, in one digital mode only: FT4 and
//    FT8 on the same band are a dupe (§2.3);
//  - multiplier: canton per band (§2.6);
//  - the two digital contest days are separate contests (§2.7).
//
// So a dupe or a worked canton is decided by the QSOs of the current
// UTC day on the current band, whatever the mode, and never by the
// ADIF log of all times.
//
// The canton book remembers the canton each station sent in an
// exchange heard on the band (e.g. "HB9AAA HB9BBB 1A BE": HB9BBB is in
// BE). A CQ carries only a locator, so the book shows the canton of a
// CQing station before it is called. The book is kept in a text file
// and carried over to the next contest day and year.
//
// This class only needs QtCore so that it can be unit tested.
//
class SwissContest final
  : public QObject
{
  Q_OBJECT

public:
  struct Worked
  {
    QString band;               // "80m", "40m", ...
    QString call;
    QString canton;             // may be empty if not known
    QDateTime when;             // UTC
  };

  explicit SwissContest (QObject * parent = nullptr);
  ~SwissContest ();

  static QStringList const& cantons (); // the 26 abbreviations, AG ... ZH
  static bool is_canton (QString const&);

  // the canton at the end of a received exchange as logged, e.g. "599 BE"
  static QString canton_of_exchange (QString const& exchange);

  // A decoded Field Day type message carrying a canton, e.g.
  // "HB9AAA HB9BBB R 1A BE": returns true and the sender and its canton.
  // Time, SNR, DT, frequency columns in front of the message are allowed.
  static bool parse_exchange (QString const& decoded, QString * sender, QString * canton);

  // the call as a key: upper case, without hash brackets
  static QString normalized_call (QString const&);

  // canton book
  void set_book_path (QString const& path); // loads the book
  QString book_path () const {return book_path_;}
  void learn (QString const& call, QString const& canton, QDateTime const& when = QDateTime::currentDateTimeUtc ());
  // returns true if a canton was learned
  bool learn_from_decode (QString const& decoded, QDateTime const& when = QDateTime::currentDateTimeUtc ());
  QString canton (QString const& call) const; // empty if not known
  int book_size () const {return book_.size ();}
  void save () const;

  // contest log
  void set_worked (QList<Worked> const&);
  bool dupe (QString const& call, QString const& band, QDate const& day = today ()) const;
  bool canton_worked (QString const& canton, QString const& band, QDate const& day = today ()) const;
  QStringList cantons_worked (QString const& band, QDate const& day = today ()) const;
  QStringList cantons_missing (QString const& band, QDate const& day = today ()) const;
  int qsos (QDate const& day = today ()) const;

  // calls of the book from a canton not yet worked on the band, most
  // recently heard first
  QStringList known_calls (QString const& canton, QString const& band, int max = 6
                           , QDate const& day = today ()) const;

  enum class Status {Dupe, NewMultiplier, NewCall, UnknownCanton};
  // the value of a QSO with this station on this band
  Status status (QString const& call, QString const& band, QDate const& day = today ()) const;

  static QDate today () {return QDateTime::currentDateTimeUtc ().date ();}

  //
  // Period parity. A station transmits in the even or the odd periods
  // (WSJT-X "Tx even/1st"). While calling CQ we hear only the stations
  // of the other parity: the ones transmitting in our own parity are in
  // a blind spot, they cannot hear our CQs either. The parity of each
  // station heard is kept for a few minutes, as it changes whenever the
  // station goes from running to search and pounce or back.
  //
  // 0: even ("Tx even/1st" checked), 1: odd; from the time of a decode
  static int parity_of_time (unsigned seconds_of_day, double tr_period);
  void heard (QString const& call, int parity, bool cq
              , QDateTime const& when = QDateTime::currentDateTimeUtc ());
  // -1 if not heard within max_age seconds
  int parity (QString const& call, QDateTime const& now = QDateTime::currentDateTimeUtc ()
              , int max_age = parity_max_age) const;

  struct ParityLoad
  {
    int cq_stations;            // stations calling CQ, not dupes on the band
    int new_multipliers;        // of which with a canton new on the band
    int value;                  // a new multiplier counts twice
  };
  ParityLoad parity_load (int parity, QString const& band
                          , QDateTime const& now = QDateTime::currentDateTimeUtc ()
                          , int max_age = parity_max_age) const;
  // true when more is to be had by calling CQ in the other parity:
  // the stations calling CQ in our own parity cannot hear us, and they
  // listen while the other parity transmits
  bool suggest_parity_flip (int my_tx_parity, QString const& band
                            , QDateTime const& now = QDateTime::currentDateTimeUtc ()) const;

  static constexpr int parity_max_age {5 * 60};

  Q_SIGNAL void changed () const;

private:
  struct Entry
  {
    QString canton;
    QDateTime heard;
  };

  void load ();
  void schedule_save ();

  QString book_path_;
  struct Heard
  {
    int parity;
    bool cq;
    QDateTime when;
  };

  QHash<QString, Entry> book_;
  QHash<QString, Heard> heard_;
  QList<Worked> worked_;
  QTimer save_timer_;
  bool mutable dirty_;
};

#endif
