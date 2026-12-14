#ifndef CALL_RANKER_HPP_
#define CALL_RANKER_HPP_

#include <QDateTime>
#include <QHash>
#include <QString>

//
// Which CQ to answer: Best S+P scores each CQ of a period as
//
//    value x chance
//
// The value comes from the decode highlighting (a new multiplier or
// DXCC is worth more than a new call; a dupe is worth nothing). The
// chance that the QSO is completed is estimated from what was heard on
// the band in the last periods:
//
//  - the signal report: a station heard well is likely to hear us,
//    a weak one probably not, the more so with little power;
//  - the pile-up: every other station calling the CQer lowers our
//    chance to be the one answered;
//  - a station that is busy in a QSO with someone else;
//  - a station that we called in vain a few minutes ago.
//
// It also tells when the station we call is working someone else, so
// that we stop calling it.
//
// Only needs QtCore so that it can be unit tested.
//
class CallRanker final
{
public:
  CallRanker ();

  // every decoded message, e.g. "CQ XMAS HB9AAA JN47", "HB9AAA HB9BBB -12"
  void observe (QString const& message, QDateTime const& when = QDateTime::currentDateTimeUtc ());

  // we gave up calling this station
  void failed (QString const& call, QDateTime const& when = QDateTime::currentDateTimeUtc ());

  double chance (QString const& call, int snr, double tr_period
                 , QDateTime const& now = QDateTime::currentDateTimeUtc (), QString const& my_call = {}) const;
  double score (double value, QString const& call, int snr, double tr_period
                , QDateTime const& now = QDateTime::currentDateTimeUtc (), QString const& my_call = {}) const
  {
    return value * chance (call, snr, tr_period, now, my_call);
  }

  // distinct stations heard calling this one in the last two periods
  int callers (QString const& call, double tr_period, QDateTime const& now = QDateTime::currentDateTimeUtc ()
               , QString const& my_call = {}) const;

  // A message from dx to a third station that continues a QSO with it,
  // not a final RR73 or 73: dx is working someone else, not us.
  static bool working_other (QString const& message, QString const& dx, QString const& my_call);

  // to and from of a message, with directed CQs like "CQ XMAS" or
  // "CQ DX" as to; false if not a two-call message
  static bool parse (QString const& message, QString * to, QString * from, QString * rest = nullptr);

  // the SNR at which a station is half likely to hear us
  static constexpr double snr_half {-12.};

private:
  static QString base (QString const&);

  struct Last
  {
    QString to;
    bool active;                // in a QSO with "to", not final
    QDateTime when;
  };
  QHash<QString, Last> last_;                         // by sender
  QHash<QString, QHash<QString, QDateTime>> callers_; // by called station
  QHash<QString, QDateTime> failed_;
  QDateTime pruned_;

  void prune (QDateTime const& now);
};

#endif
