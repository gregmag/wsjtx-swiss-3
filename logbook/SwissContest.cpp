#include "SwissContest.hpp"

#include <algorithm>
#include <cmath>
#include <QFile>
#include <QSaveFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QDir>
#include <QFileInfo>

#include "moc_SwissContest.cpp"

namespace
{
  // the order of the Field Day section table in lib/77bit/packjt77.f90
  QStringList const canton_list {
    "AG", "AI", "AR", "BE", "BL", "BS", "FR", "GE", "GL", "GR",
    "JU", "LU", "NE", "NW", "OW", "SG", "SH", "SO", "SZ", "TG",
    "TI", "UR", "VD", "VS", "ZG", "ZH"};

  // "<call1> <call2> [R ]<n><class> <canton>" at the end of the line
  QRegularExpression const exchange_re {
    R"((?:^|\s)<?([A-Z0-9/]{3,})>?\s+<?([A-Z0-9/]{3,})>?\s+(?:R\s+)?\d{1,2}[A-F]\s+([A-Z]{2})\s*$)"};

  // AP decodes and low confidence decodes are not trusted
  QRegularExpression const ap_re {R"(\?|\s[aq][0-9])"};

  char const * const book_header = "# WSJT-SWISS canton book: call canton last-heard-UTC";
}

SwissContest::SwissContest (QObject * parent)
  : QObject {parent}
  , dirty_ {false}
{
  save_timer_.setSingleShot (true);
  save_timer_.setInterval (10 * 1000);
  connect (&save_timer_, &QTimer::timeout, this, &SwissContest::save);
}

SwissContest::~SwissContest ()
{
  save ();
}

QStringList const& SwissContest::cantons ()
{
  return canton_list;
}

bool SwissContest::is_canton (QString const& canton)
{
  return canton_list.contains (canton);
}

QString SwissContest::canton_of_exchange (QString const& exchange)
{
  auto words = exchange.trimmed ().toUpper ().split (' ', Qt::SkipEmptyParts);
  if (words.size () && is_canton (words.last ())) return words.last ();
  return {};
}

QString SwissContest::normalized_call (QString const& call)
{
  auto result = call.trimmed ().toUpper ();
  result.remove ('<');
  result.remove ('>');
  return result;
}

bool SwissContest::parse_exchange (QString const& decoded, QString * sender, QString * canton)
{
  auto line = decoded.left (decoded.indexOf (QChar::Nbsp)).trimmed ();
  if (line.contains (ap_re)) return false;
  auto match = exchange_re.match (line);
  if (!match.hasMatch () || !is_canton (match.captured (3))) return false;
  if (sender) *sender = normalized_call (match.captured (2));
  if (canton) *canton = match.captured (3);
  return true;
}

void SwissContest::set_book_path (QString const& path)
{
  if (path == book_path_) return;
  save ();
  book_path_ = path;
  load ();
  Q_EMIT changed ();
}

void SwissContest::load ()
{
  book_.clear ();
  QFile file {book_path_};
  if (book_path_.isEmpty () || !file.open (QIODevice::ReadOnly | QIODevice::Text)) return;
  QTextStream in {&file};
  while (!in.atEnd ())
    {
      auto line = in.readLine ().trimmed ();
      if (line.isEmpty () || line.startsWith ('#')) continue;
      auto words = line.split (' ', Qt::SkipEmptyParts);
      if (words.size () < 2 || !is_canton (words[1])) continue;
      QDateTime heard;
      if (words.size () > 2)
        {
          heard = QDateTime::fromString (words[2], Qt::ISODate);
          heard.setTimeSpec (Qt::UTC);
        }
      auto call = normalized_call (words[0]);
      auto pos = book_.find (call);
      if (pos == book_.end () || pos->heard < heard)
        {
          book_[call] = Entry {words[1], heard};
        }
    }
  dirty_ = false;
}

void SwissContest::save () const
{
  if (!dirty_ || book_path_.isEmpty ()) return;
  QDir {}.mkpath (QFileInfo {book_path_}.absolutePath ());
  QSaveFile file {book_path_};
  if (!file.open (QIODevice::WriteOnly | QIODevice::Text)) return;
  QTextStream out {&file};
  out << book_header << '\n';
  auto calls = book_.keys ();
  std::sort (calls.begin (), calls.end ());
  for (auto const& call : calls)
    {
      auto const& entry = book_[call];
      out << call << ' ' << entry.canton;
      if (entry.heard.isValid ()) out << ' ' << entry.heard.toUTC ().toString (Qt::ISODate);
      out << '\n';
    }
  out.flush ();
  if (file.commit ()) dirty_ = false;
}

void SwissContest::schedule_save ()
{
  dirty_ = true;
  if (!save_timer_.isActive ()) save_timer_.start ();
}

void SwissContest::learn (QString const& call0, QString const& canton, QDateTime const& when)
{
  auto call = normalized_call (call0);
  if (call.size () < 3 || call.contains ('.') || !is_canton (canton)) return;
  auto pos = book_.find (call);
  if (pos != book_.end ())
    {
      // older news, e.g. a QSO of last year in the contest log
      if (when.isValid () && pos->heard.isValid () && pos->heard >= when) return;
      auto const moved = pos->canton != canton;
      pos->canton = canton;
      pos->heard = when;
      schedule_save ();
      if (moved) Q_EMIT changed ();
      return;
    }
  book_[call] = Entry {canton, when};
  schedule_save ();
  Q_EMIT changed ();
}

bool SwissContest::learn_from_decode (QString const& decoded, QDateTime const& when)
{
  QString sender;
  QString canton;
  if (!parse_exchange (decoded, &sender, &canton)) return false;
  learn (sender, canton, when);
  return true;
}

QString SwissContest::canton (QString const& call) const
{
  auto pos = book_.find (normalized_call (call));
  return pos != book_.end () ? pos->canton : QString {};
}

void SwissContest::set_worked (QList<Worked> const& worked)
{
  worked_.clear ();
  for (auto w : worked)
    {
      w.call = normalized_call (w.call);
      if (w.canton.size ())
        {
          learn (w.call, w.canton, w.when);
        }
      else
        {
          w.canton = canton (w.call);
        }
      worked_ << w;
    }
  Q_EMIT changed ();
}

bool SwissContest::dupe (QString const& call0, QString const& band, QDate const& day) const
{
  auto call = normalized_call (call0);
  for (auto const& w : worked_)
    {
      if (w.when.date () == day && w.band == band && w.call == call) return true;
    }
  return false;
}

bool SwissContest::canton_worked (QString const& canton, QString const& band, QDate const& day) const
{
  for (auto const& w : worked_)
    {
      if (w.when.date () == day && w.band == band && w.canton == canton) return true;
    }
  return false;
}

QStringList SwissContest::cantons_worked (QString const& band, QDate const& day) const
{
  QStringList result;
  for (auto const& canton : canton_list)
    {
      if (canton_worked (canton, band, day)) result << canton;
    }
  return result;
}

QStringList SwissContest::cantons_missing (QString const& band, QDate const& day) const
{
  QStringList result;
  for (auto const& canton : canton_list)
    {
      if (!canton_worked (canton, band, day)) result << canton;
    }
  return result;
}

int SwissContest::qsos (QDate const& day) const
{
  return std::count_if (worked_.begin (), worked_.end (), [&day] (Worked const& w) {
      return w.when.date () == day;
    });
}

QStringList SwissContest::known_calls (QString const& canton, QString const& band, int max, QDate const& day) const
{
  QList<QPair<QDateTime, QString>> found;
  for (auto pos = book_.begin (); pos != book_.end (); ++pos)
    {
      if (pos->canton == canton && !dupe (pos.key (), band, day))
        {
          found << qMakePair (pos->heard, pos.key ());
        }
    }
  std::sort (found.begin (), found.end (), [] (QPair<QDateTime, QString> const& a, QPair<QDateTime, QString> const& b) {
      if (a.first != b.first) return a.first > b.first; // most recent first
      return a.second < b.second;
    });
  QStringList result;
  for (auto const& item : found)
    {
      if (result.size () >= max) break;
      result << item.second;
    }
  return result;
}

auto SwissContest::status (QString const& call, QString const& band, QDate const& day) const -> Status
{
  if (dupe (call, band, day)) return Status::Dupe;
  auto c = canton (call);
  if (c.isEmpty ()) return Status::UnknownCanton;
  return canton_worked (c, band, day) ? Status::NewCall : Status::NewMultiplier;
}

int SwissContest::parity_of_time (unsigned seconds_of_day, double tr_period)
{
  if (tr_period <= 0.) return 0;
  // the time of an FT4 decode is the period start truncated to whole
  // seconds, e.g. 7 for 7.5 s, so round to the nearest period
  return static_cast<int> (std::lround (seconds_of_day / tr_period)) % 2;
}

void SwissContest::heard (QString const& call0, int parity, bool cq, QDateTime const& when)
{
  auto call = normalized_call (call0);
  if (call.size () < 3 || call.contains ('.') || parity < 0 || parity > 1) return;
  heard_[call] = Heard {parity, cq, when};
}

int SwissContest::parity (QString const& call, QDateTime const& now, int max_age) const
{
  auto pos = heard_.find (normalized_call (call));
  if (pos == heard_.end () || !pos->when.isValid () || pos->when.secsTo (now) > max_age) return -1;
  return pos->parity;
}

auto SwissContest::parity_load (int parity, QString const& band, QDateTime const& now, int max_age) const -> ParityLoad
{
  ParityLoad load {0, 0, 0};
  auto const day = now.date ();
  for (auto pos = heard_.begin (); pos != heard_.end (); ++pos)
    {
      if (!pos->cq || pos->parity != parity || !pos->when.isValid ()
          || pos->when.secsTo (now) > max_age || pos->when > now.addSecs (60))
        {
          continue;
        }
      switch (status (pos.key (), band, day))
        {
        case Status::Dupe:
          break;
        case Status::NewMultiplier:
          ++load.cq_stations;
          ++load.new_multipliers;
          load.value += 2;
          break;
        default:
          ++load.cq_stations;
          ++load.value;
          break;
        }
    }
  return load;
}

bool SwissContest::suggest_parity_flip (int my_tx_parity, QString const& band, QDateTime const& now) const
{
  if (my_tx_parity < 0 || my_tx_parity > 1) return false;
  auto const own = parity_load (my_tx_parity, band, now);
  auto const other = parity_load (1 - my_tx_parity, band, now);
  // some hysteresis, a change of parity is not free
  return own.value >= other.value + 2;
}
