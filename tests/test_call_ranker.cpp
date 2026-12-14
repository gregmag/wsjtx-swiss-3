#include <QtTest>

#include "logbook/CallRanker.hpp"

namespace
{
  QDateTime utc (QString const& iso)
  {
    auto t = QDateTime::fromString (iso, Qt::ISODate);
    t.setTimeSpec (Qt::UTC);
    return t;
  }
  constexpr double ft8 {15.};
}

class TestCallRanker final : public QObject
{
  Q_OBJECT

private Q_SLOTS:
  void parsesMessages_data ()
  {
    QTest::addColumn<QString> ("message");
    QTest::addColumn<bool> ("ok");
    QTest::addColumn<QString> ("to");
    QTest::addColumn<QString> ("from");
    QTest::addColumn<QString> ("rest");

    QTest::newRow ("CQ") << "CQ HB9AAA JN36" << true << "CQ" << "HB9AAA" << "JN36";
    QTest::newRow ("CQ XMAS") << "CQ XMAS HB9AAA JN36" << true << "CQ XMAS" << "HB9AAA" << "JN36";
    QTest::newRow ("CQ DX") << "CQ DX MI7XHT IO64" << true << "CQ DX" << "MI7XHT" << "IO64";
    QTest::newRow ("CQ no grid") << "CQ GB26YOTA" << true << "CQ" << "GB26YOTA" << "";
    QTest::newRow ("report") << "HB9GFV F4GEY +05" << true << "HB9GFV" << "F4GEY" << "+05";
    QTest::newRow ("hashed") << "<OR82NUTS> PA0EBG JO32" << true << "OR82NUTS" << "PA0EBG" << "JO32";
    QTest::newRow ("TU") << "TU; HB9AAA HB9BBB 1A BE" << true << "HB9AAA" << "HB9BBB" << "1A BE";
    QTest::newRow ("unknown hash") << "<...> RY7G LN14" << false << "" << "" << "";
    QTest::newRow ("free text") << "QSY DX" << false << "" << "" << "";
    QTest::newRow ("garbage") << "677601BA0283697073" << false << "" << "" << "";
  }

  void parsesMessages ()
  {
    QFETCH (QString, message);
    QFETCH (bool, ok);
    QFETCH (QString, to);
    QFETCH (QString, from);
    QFETCH (QString, rest);
    QString t, f, r;
    QCOMPARE (CallRanker::parse (message, &t, &f, &r), ok);
    if (ok)
      {
        QCOMPARE (t, to);
        QCOMPARE (f, from);
        QCOMPARE (r, rest);
      }
  }

  void strongSignalsAreLikelier ()
  {
    CallRanker ranker;
    auto const now = utc ("2026-12-12T14:33:30");
    auto strong = ranker.chance ("DK4AR", +5, ft8, now);
    auto half = ranker.chance ("DK4AR", int (CallRanker::snr_half), ft8, now);
    auto weak = ranker.chance ("DK4AR", -20, ft8, now);
    QVERIFY (strong > 0.95);
    QVERIFY (qAbs (half - 0.5) < 0.01);
    QVERIFY (weak < 0.1);
  }

  void pileUpLowersTheChance ()
  {
    CallRanker ranker;
    auto const t = utc ("2026-12-12T14:33:00");
    ranker.observe ("CQ G4DBW JO01", t);
    ranker.observe ("G4DBW UB1API JO01", t.addSecs (15));
    ranker.observe ("G4DBW M6WNT JO01", t.addSecs (15));
    ranker.observe ("G4DBW HB9GFV JN36", t.addSecs (15)); // ourselves
    auto const now = t.addSecs (30);
    QCOMPARE (ranker.callers ("G4DBW", ft8, now, "HB9GFV"), 2);
    QVERIFY (ranker.chance ("G4DBW", 0, ft8, now, "HB9GFV") < 0.5 * ranker.chance ("HA1BF", 0, ft8, now, "HB9GFV"));
    // forgotten after two periods
    QCOMPARE (ranker.callers ("G4DBW", ft8, now.addSecs (60), "HB9GFV"), 0);
  }

  void busyStationsAndFailuresCount ()
  {
    CallRanker ranker;
    auto const t = utc ("2026-12-12T14:34:30");
    ranker.observe ("PD2HVT F4GEY -11", t);   // F4GEY in a QSO
    QVERIFY (ranker.chance ("F4GEY", 0, ft8, t.addSecs (15)) < 0.35);
    ranker.observe ("CQ F4GEY JN18", t.addSecs (30)); // free again
    QVERIFY (ranker.chance ("F4GEY", 0, ft8, t.addSecs (45)) > 0.9);
    ranker.failed ("F4GEY", t.addSecs (45));
    QVERIFY (ranker.chance ("F4GEY", 0, ft8, t.addSecs (60)) < 0.3);
    QVERIFY (ranker.chance ("F4GEY", 0, ft8, t.addSecs (6 * 60)) > 0.9);
  }

  // Saturday 14:33:30: F4GEY answered our CQ, then worked GB6XMS and
  // PD2HVT while we kept sending R+05
  void seesTheStationWorkingSomeoneElse ()
  {
    QVERIFY (!CallRanker::working_other ("HB9GFV F4GEY +05", "F4GEY", "HB9GFV"));
    QVERIFY (!CallRanker::working_other ("GB6XMS F4GEY RR73", "F4GEY", "HB9GFV"));
    QVERIFY (CallRanker::working_other ("PD2HVT F4GEY -11", "F4GEY", "HB9GFV"));
    QVERIFY (CallRanker::working_other ("PD2HVT F4GEY R-11", "F4GEY", "HB9GFV"));
    QVERIFY (!CallRanker::working_other ("CQ F4GEY JN18", "F4GEY", "HB9GFV"));
    QVERIFY (!CallRanker::working_other ("PD2HVT DK9NP -11", "F4GEY", "HB9GFV"));
    QVERIFY (!CallRanker::working_other ("<HB9GFV> F4GEY R-11", "F4GEY", "HB9GFV/P"));
    QVERIFY (CallRanker::working_other ("PD2HVT F4GEY/P -11", "F4GEY", "HB9GFV"));
  }

  void bestScoreWins ()
  {
    CallRanker ranker;
    auto const t = utc ("2026-12-12T14:47:30");
    ranker.observe ("CQ G4DBW JO01", t);
    ranker.observe ("G4DBW UT8NR JO01", t);
    ranker.observe ("G4DBW EU6AV JO01", t);
    ranker.observe ("CQ HA1BF JN86", t);
    auto const now = t.addSecs (5);
    // a new multiplier at -18 dB is worth less than a new call at +12
    auto weak_mult = ranker.score (3., "S56LKP", -18, ft8, now);
    auto strong_new = ranker.score (1., "HA1BF", 12, ft8, now);
    QVERIFY (strong_new > weak_mult);
    // but a strong multiplier beats a strong new call
    QVERIFY (ranker.score (3., "DK4AR", 6, ft8, now) > strong_new);
    // a pile-up halves a strong station
    QVERIFY (ranker.score (1., "G4DBW", 12, ft8, now) < 0.5 * strong_new);
    // and nothing is worth a dupe
    QCOMPARE (ranker.score (0., "HA1BF", 12, ft8, now), 0.);
  }
};

QTEST_GUILESS_MAIN (TestCallRanker)
#include "test_call_ranker.moc"
