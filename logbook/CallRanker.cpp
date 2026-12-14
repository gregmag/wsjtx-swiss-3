#include "CallRanker.hpp"

#include <cmath>
#include <QRegularExpression>
#include <QStringList>

namespace
{
  // the word after CQ in a directed CQ: "CQ DX", "CQ XMAS", "CQ 290"
  QRegularExpression const cq_direction_re {R"(^(DX|[A-Z]{1,4}|\d{3})$)"};

  bool is_cq (QString const& to)
  {
    return to.startsWith ("CQ") || to.startsWith ("QRZ") || to.startsWith ("DE");
  }

  bool looks_like_call (QString const& word)
  {
    return word.size () >= 3 && word.contains (QRegularExpression {"[0-9]"})
      && word.contains (QRegularExpression {"[A-Z]"}) && !word.contains ('.');
  }

  bool is_final (QString const& rest)
  {
    auto const r = rest.trimmed ();
    return r == "RR73" || r == "73" || r == "RRR";
  }

  constexpr int keep_secs {10 * 60};
  constexpr int failed_secs {5 * 60};
}

CallRanker::CallRanker ()
{
}

QString CallRanker::base (QString const& call0)
{
  auto call = call0.trimmed ().toUpper ();
  call.remove ('<');
  call.remove ('>');
  auto parts = call.split ('/');
  QString longest;
  for (auto const& part : parts) if (part.size () > longest.size ()) longest = part;
  return longest;
}

bool CallRanker::parse (QString const& message0, QString * to, QString * from, QString * rest)
{
  auto message = message0.trimmed ().toUpper ();
  if (message.startsWith ("TU; ")) message = message.mid (4);
  message.remove ('<');
  message.remove ('>');
  auto words = message.split (' ', Qt::SkipEmptyParts);
  if (words.size () < 2) return false;
  int from_index = 1;
  QString t = words[0];
  if (is_cq (words[0]) && words.size () >= 3 && cq_direction_re.match (words[1]).hasMatch ()
      && looks_like_call (words[2]))
    {
      t = words[0] + ' ' + words[1];
      from_index = 2;
    }
  if (!looks_like_call (words[from_index])) return false;
  if (!is_cq (t) && !looks_like_call (t)) return false;
  if (to) *to = t;
  if (from) *from = words[from_index];
  if (rest) *rest = QStringList {words.mid (from_index + 1)}.join (' ');
  return true;
}

void CallRanker::observe (QString const& message, QDateTime const& when)
{
  QString to;
  QString from;
  QString rest;
  if (!parse (message, &to, &from, &rest)) return;
  bool const cq = is_cq (to);
  bool const final = is_final (rest);
  last_[from] = Last {to, !cq && !final, when};
  if (!cq && !final)
    {
      callers_[to][from] = when;
    }
  prune (when);
}

void CallRanker::failed (QString const& call, QDateTime const& when)
{
  if (call.size ()) failed_[base (call)] = when;
}

int CallRanker::callers (QString const& call0, double tr_period, QDateTime const& now, QString const& my_call) const
{
  auto const call = call0.trimmed ().toUpper ().remove ('<').remove ('>');
  auto const me = base (my_call);
  auto const window = 2. * tr_period + 2.;
  int n {0};
  auto pos = callers_.find (call);
  if (pos == callers_.end ()) return 0;
  for (auto c = pos->begin (); c != pos->end (); ++c)
    {
      if (me.size () && base (c.key ()) == me) continue;
      auto age = c.value ().msecsTo (now) / 1000.;
      if (age >= -1. && age <= window) ++n;
    }
  return n;
}

double CallRanker::chance (QString const& call0, int snr, double tr_period, QDateTime const& now
                           , QString const& my_call) const
{
  auto const call = call0.trimmed ().toUpper ().remove ('<').remove ('>');
  // likely to hear us when we hear it well
  double p = 1. / (1. + std::exp (-(snr - snr_half) / 3.));
  // a pile-up: others are calling too
  p /= 1. + 0.7 * callers (call, tr_period, now, my_call);
  // busy in a QSO with someone else
  auto last = last_.find (call);
  if (last != last_.end () && last->active
      && last->when.msecsTo (now) / 1000. <= 2. * tr_period + 2.)
    {
      p *= 0.3;
    }
  // called in vain a few minutes ago
  auto f = failed_.find (base (call));
  if (f != failed_.end () && f->secsTo (now) <= failed_secs) p *= 0.25;
  return p;
}

bool CallRanker::working_other (QString const& message, QString const& dx, QString const& my_call)
{
  QString to;
  QString from;
  QString rest;
  if (!parse (message, &to, &from, &rest)) return false;
  if (base (from) != base (dx)) return false;
  if (is_cq (to)) return false;
  if (my_call.size () && base (to) == base (my_call)) return false;
  return !is_final (rest);
}

void CallRanker::prune (QDateTime const& now)
{
  if (pruned_.isValid () && pruned_.secsTo (now) < 60) return;
  pruned_ = now;
  for (auto pos = last_.begin (); pos != last_.end (); )
    {
      if (pos->when.secsTo (now) > keep_secs) pos = last_.erase (pos); else ++pos;
    }
  for (auto pos = callers_.begin (); pos != callers_.end (); )
    {
      for (auto c = pos->begin (); c != pos->end (); )
        {
          if (c.value ().secsTo (now) > keep_secs) c = pos->erase (c); else ++c;
        }
      if (pos->isEmpty ()) pos = callers_.erase (pos); else ++pos;
    }
  for (auto pos = failed_.begin (); pos != failed_.end (); )
    {
      if (pos.value ().secsTo (now) > keep_secs) pos = failed_.erase (pos); else ++pos;
    }
}
