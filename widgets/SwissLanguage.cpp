#include "SwissLanguage.hpp"

#include <QHash>
#include <QSettings>

namespace
{
  struct Entry
  {
    char const * english;
    char const * german;
    char const * french;
    char const * italian;
  };

  // German in Swiss spelling (ss). Keep the placeholders of the English text.
  Entry const entries[] = {
    // splash screen
    {"Swiss XMAS Contest edition of WSJT-X by K1JT et al.",
     "Ausgabe von WSJT-X (K1JT et al.) für den Swiss XMAS Contest",
     "Édition de WSJT-X (K1JT et al.) pour le Swiss XMAS Contest",
     "Edizione di WSJT-X (K1JT et al.) per lo Swiss XMAS Contest"},
    {"Swiss adaptation by HB9BLA",
     "Schweizer Anpassung: HB9BLA",
     "Adaptation suisse : HB9BLA",
     "Adattamento svizzero: HB9BLA"},
    {"Send WSJT-SWISS issue reports to",
     "Fehlermeldungen zu WSJT-SWISS an",
     "Signale les problèmes de WSJT-SWISS à",
     "Segnala i problemi di WSJT-SWISS a"},
    {"Do not show this again",
     "Nicht mehr anzeigen",
     "Ne plus afficher",
     "Non mostrare più"},

    // canton
    {"Swiss XMAS Contest", "Swiss XMAS Contest", "Swiss XMAS Contest", "Swiss XMAS Contest"},
    {"Select the canton of your station. It is sent with every contest QSO, e.g. \"599 ZH\".\n"
     "You can change it later in File > Settings > Advanced.",
     "Wähle den Kanton deiner Station. Er wird mit jedem Contest-QSO gesendet, z. B. «599 ZH».\n"
     "Du kannst ihn später unter File > Settings > Advanced ändern.",
     "Choisis le canton de ta station. Il est transmis à chaque QSO du concours, p. ex. « 599 ZH ».\n"
     "Tu pourras le modifier plus tard sous File > Settings > Advanced.",
     "Scegli il cantone della tua stazione. Viene trasmesso con ogni QSO del contest, ad es. «599 ZH».\n"
     "Potrai modificarlo più tardi in File > Settings > Advanced."},
    {"Select your canton for the Swiss XMAS Contest",
     "Wähle deinen Kanton für den Swiss XMAS Contest",
     "Choisis ton canton pour le Swiss XMAS Contest",
     "Scegli il tuo cantone per lo Swiss XMAS Contest"},
    {"OK", "OK", "OK", "OK"},
    {"Later", "Später", "Plus tard", "Più tardi"},
    {"Cancel", "Abbrechen", "Annuler", "Annulla"},
    {"Close", "Schliessen", "Fermer", "Chiudi"},
    {"Language:", "Sprache:", "Langue :", "Lingua:"},

    // new contest day
    {"Swiss XMAS - new contest day",
     "Swiss XMAS – neuer Contest-Tag",
     "Swiss XMAS – nouveau jour de concours",
     "Swiss XMAS – nuovo giorno di contest"},
    {"Your contest log holds %1 QSOs from %2 (UTC).\n\n"
     "The two digital contest days are separate contests with separate log submissions, "
     "and stations worked then may be worked again today.\n\n"
     "Start today with a new, empty contest log? The QSOs stay in your ADIF log file (wsjtx_log.adi).",
     "Dein Contest-Log enthält %1 QSOs vom %2 (UTC).\n\n"
     "Die beiden digitalen Contest-Tage sind getrennte Contests mit getrennter Logeinsendung; "
     "damals gearbeitete Stationen dürfen heute erneut gearbeitet werden.\n\n"
     "Heute mit einem neuen, leeren Contest-Log beginnen? Die QSOs bleiben in deiner ADIF-Logdatei (wsjtx_log.adi).",
     "Ton log de concours contient %1 QSO du %2 (UTC).\n\n"
     "Les deux journées numériques sont des concours distincts, avec des envois de logs distincts, "
     "et les stations contactées alors peuvent l'être à nouveau aujourd'hui.\n\n"
     "Commencer aujourd'hui avec un nouveau log de concours vide ? Les QSO restent dans ton fichier log ADIF (wsjtx_log.adi).",
     "Il tuo log del contest contiene %1 QSO del %2 (UTC).\n\n"
     "Le due giornate digitali sono contest separati con invii dei log separati, "
     "e le stazioni collegate allora possono essere collegate di nuovo oggi.\n\n"
     "Iniziare oggi con un nuovo log del contest vuoto? I QSO restano nel tuo file log ADIF (wsjtx_log.adi)."},
    {"Export that log first",
     "Zuerst dieses Log exportieren",
     "Exporter d'abord ce log",
     "Esportare prima questo log"},
    {"Start a new contest log",
     "Neues Contest-Log beginnen",
     "Commencer un nouveau log de concours",
     "Iniziare un nuovo log del contest"},
    {"Keep the log",
     "Log behalten",
     "Conserver le log",
     "Mantenere il log"},

    // Cabrillo export
    {"Cabrillo Log saved",
     "Cabrillo-Log gespeichert",
     "Log Cabrillo enregistré",
     "Log Cabrillo salvato"},
    {"The log was saved as\n%1\n\nSubmit it to the USKA log portal now?",
     "Das Log wurde gespeichert als\n%1\n\nJetzt an das USKA-Logportal senden?",
     "Le log a été enregistré sous\n%1\n\nL'envoyer maintenant au portail de logs de l'USKA ?",
     "Il log è stato salvato come\n%1\n\nInviarlo ora al portale dei log dell'USKA?"},
    {"Submit to USKA now",
     "Jetzt an die USKA senden",
     "Envoyer maintenant à l'USKA",
     "Invia ora all'USKA"},
    {"Open submission page",
     "Einsendeseite öffnen",
     "Ouvrir la page d'envoi",
     "Apri la pagina di invio"},
    {"Submit log to USKA ...",
     "Log an die USKA senden ...",
     "Envoyer le log à l'USKA ...",
     "Inviare il log all'USKA ..."},
    {"Submit Cabrillo log to USKA",
     "Cabrillo-Log an die USKA senden",
     "Envoyer un log Cabrillo à l'USKA",
     "Inviare un log Cabrillo all'USKA"},
    {"Cabrillo Log (*.cbr)",
     "Cabrillo-Log (*.cbr)",
     "Log Cabrillo (*.cbr)",
     "Log Cabrillo (*.cbr)"},
    {"Cannot open \"%1\": %2",
     "«%1» kann nicht geöffnet werden: %2",
     "Impossible d'ouvrir « %1 » : %2",
     "Impossibile aprire «%1»: %2"},

    {"Continue", "Weiter", "Continuer", "Continua"},
    {"Current contest log (%1 UTC). A Cabrillo file will be created automatically.",
     "Aktuelles Contestlog (%1 UTC). Die Cabrillo-Datei wird automatisch erstellt.",
     "Log du concours actuel (%1 UTC). Le fichier Cabrillo sera créé automatiquement.",
     "Log del contest attuale (%1 UTC). Il file Cabrillo verrà creato automaticamente."},
    {"Enter your callsign and an email address for the confirmation.",
     "Trage dein Rufzeichen und eine E-Mail-Adresse für die Bestätigung ein.",
     "Saisis ton indicatif et une adresse e-mail pour la confirmation.",
     "Inserisci il nominativo e un indirizzo e-mail per la conferma."},
    {"Cannot create the Cabrillo log directory.",
     "Das Verzeichnis für das Cabrillo-Log konnte nicht erstellt werden.",
     "Impossible de créer le dossier du log Cabrillo.",
     "Impossibile creare la cartella del log Cabrillo."},
    {"The contest log is empty. Complete a contest QSO before submitting.",
     "Das Contestlog ist leer. Führe vor dem Einreichen ein Contest-QSO durch.",
     "Le log du concours est vide. Effectue un QSO de concours avant de l'envoyer.",
     "Il log del contest è vuoto. Completa un QSO di contest prima dell'invio."},

    // submission window
    {"Submit log to USKA",
     "Log an die USKA senden",
     "Envoyer le log à l'USKA",
     "Inviare il log all'USKA"},
    {"Log file:", "Logdatei:", "Fichier log :", "File di log:"},
    {"Callsign:", "Rufzeichen:", "Indicatif :", "Nominativo:"},
    {"QSOs:", "QSOs:", "QSO :", "QSO:"},
    {"Contest:", "Contest:", "Concours :", "Contest:"},
    {"Email for the confirmation:",
     "E-Mail für die Bestätigung:",
     "E-mail pour la confirmation :",
     "E-mail per la conferma:"},
    {"I declare that I have adhered strictly to the contest rules and regulations as well as "
     "the provisions of my license.",
     "Ich erkläre, dass ich das Wettbewerbsreglement sowie die Bestimmungen meiner Konzession "
     "genau eingehalten habe.",
     "Je déclare avoir strictement respecté le règlement du concours ainsi que les dispositions "
     "de ma concession.",
     "Dichiaro di aver rispettato rigorosamente il regolamento del contest e le disposizioni "
     "della mia concessione."},
    {"I make this declaration",
     "Ich gebe diese Erklärung ab",
     "Je fais cette déclaration",
     "Faccio questa dichiarazione"},
    {"Submit log", "Log senden", "Envoyer le log", "Invia il log"},
    {"Use the web page instead",
     "Stattdessen die Webseite verwenden",
     "Utiliser plutôt la page web",
     "Usa invece la pagina web"},
    {"HTTP status %1", "HTTP-Status %1", "Statut HTTP %1", "Stato HTTP %1"},
    {"Fetching the open contests from %1 ...",
     "Offene Contests werden von %1 abgerufen ...",
     "Récupération des concours ouverts depuis %1 ...",
     "Recupero dei contest aperti da %1 ..."},
    {"The USKA log portal could not be reached.",
     "Das USKA-Logportal ist nicht erreichbar.",
     "Le portail de logs de l'USKA est injoignable.",
     "Il portale dei log dell'USKA non è raggiungibile."},
    {"The portal has no open contest at the moment. Each contest opens for submissions after it "
     "has taken place.",
     "Das Portal hat zurzeit keinen offenen Contest. Jeder Contest wird nach seiner Durchführung "
     "für Einsendungen geöffnet.",
     "Le portail n'a actuellement aucun concours ouvert. Chaque concours est ouvert aux envois "
     "après son déroulement.",
     "Il portale non ha al momento alcun contest aperto. Ogni contest viene aperto agli invii "
     "dopo il suo svolgimento."},
    {"Contest preselected from the QSO date; check it.",
     "Contest anhand des QSO-Datums vorgewählt; bitte prüfe ihn.",
     "Concours présélectionné d'après la date des QSO ; vérifie-le.",
     "Contest preselezionato in base alla data dei QSO; verificalo."},
    {"Choose the contest of this log.",
     "Wähle den Contest dieses Logs.",
     "Choisis le concours de ce log.",
     "Scegli il contest di questo log."},
    {"Cannot read %1: %2",
     "%1 kann nicht gelesen werden: %2",
     "Impossible de lire %1 : %2",
     "Impossibile leggere %1: %2"},
    {"Uploading the log for checking ...",
     "Das Log wird zur Prüfung hochgeladen ...",
     "Envoi du log pour vérification ...",
     "Caricamento del log per la verifica ..."},
    {"The log could not be uploaded.",
     "Das Log konnte nicht hochgeladen werden.",
     "Le log n'a pas pu être envoyé.",
     "Non è stato possibile caricare il log."},
    {"The portal rejected the log:",
     "Das Portal hat das Log abgelehnt:",
     "Le portail a refusé le log :",
     "Il portale ha rifiutato il log:"},
    {"Please correct the log and submit it again.",
     "Bitte korrigiere das Log und sende es erneut ein.",
     "Corrige le log et envoie-le à nouveau.",
     "Correggi il log e invialo di nuovo."},
    {"Unexpected answer from the portal (%1).",
     "Unerwartete Antwort des Portals (%1).",
     "Réponse inattendue du portail (%1).",
     "Risposta inattesa del portale (%1)."},
    {"The portal found these issues:",
     "Das Portal hat diese Probleme gefunden:",
     "Le portail a trouvé ces problèmes :",
     "Il portale ha trovato questi problemi:"},
    {"The portal found %1 issue(s) in the log, listed in the window. Invalid QSOs may reduce the "
     "score.\n\nSubmit the log anyway?",
     "Das Portal hat %1 Problem(e) im Log gefunden; sie sind im Fenster aufgeführt. Ungültige QSOs "
     "können die Punktzahl verringern.\n\nLog trotzdem senden?",
     "Le portail a trouvé %1 problème(s) dans le log, indiqués dans la fenêtre. Des QSO non "
     "valables peuvent réduire le score.\n\nEnvoyer le log quand même ?",
     "Il portale ha trovato %1 problema/i nel log, elencati nella finestra. QSO non validi possono "
     "ridurre il punteggio.\n\nInviare comunque il log?"},
    {"Submit anyway", "Trotzdem senden", "Envoyer quand même", "Invia comunque"},
    {"Submission cancelled.",
     "Einsendung abgebrochen.",
     "Envoi annulé.",
     "Invio annullato."},
    {"The portal suggests no category for this log; please submit it on the web page.",
     "Das Portal schlägt für dieses Log keine Kategorie vor; bitte sende es über die Webseite.",
     "Le portail ne propose aucune catégorie pour ce log ; envoie-le via la page web.",
     "Il portale non propone alcuna categoria per questo log; invialo tramite la pagina web."},
    {"The portal did not accept the details.",
     "Das Portal hat die Angaben nicht akzeptiert.",
     "Le portail n'a pas accepté les informations.",
     "Il portale non ha accettato i dati."},
    {"Submitting the log ...",
     "Das Log wird gesendet ...",
     "Envoi du log ...",
     "Invio del log ..."},
    {"The portal's answer was not the expected confirmation.",
     "Die Antwort des Portals war nicht die erwartete Bestätigung.",
     "La réponse du portail n'était pas la confirmation attendue.",
     "La risposta del portale non era la conferma attesa."},
    {"The log may have been received anyway: if a confirmation email from the portal arrives, "
     "it was. Otherwise try again, or use the web page.",
     "Das Log ist möglicherweise trotzdem angekommen: Wenn eine Bestätigungs-E-Mail des Portals "
     "eintrifft, ist es angekommen. Andernfalls versuche es erneut oder verwende die Webseite.",
     "Le log a peut-être été reçu malgré tout : si un e-mail de confirmation du portail arrive, "
     "c'est le cas. Sinon, réessaie ou utilise la page web.",
     "Il log potrebbe essere stato ricevuto comunque: se arriva un'e-mail di conferma dal portale, "
     "è stato ricevuto. Altrimenti riprova o usa la pagina web."},
    {"Nothing was submitted. You can try again, or use the web page.",
     "Es wurde nichts gesendet. Du kannst es erneut versuchen oder die Webseite verwenden.",
     "Rien n'a été envoyé. Tu peux réessayer ou utiliser la page web.",
     "Non è stato inviato nulla. Puoi riprovare o usare la pagina web."},
    {"USKA has received your log for \"%1\" (category %2).\n\n"
     "A confirmation with the log attached is sent to %3; it is the official receipt. "
     "If it does not arrive, check your spam folder.",
     "Die USKA hat dein Log für «%1» (Kategorie %2) erhalten.\n\n"
     "Eine Bestätigung mit dem Log im Anhang wird an %3 gesendet; sie ist die offizielle "
     "Empfangsbestätigung. Falls sie nicht ankommt, prüfe den Spam-Ordner.",
     "L'USKA a reçu ton log pour « %1 » (catégorie %2).\n\n"
     "Une confirmation avec le log en pièce jointe est envoyée à %3 ; c'est l'accusé de réception "
     "officiel. Si elle n'arrive pas, vérifie ton dossier de spam.",
     "L'USKA ha ricevuto il tuo log per «%1» (categoria %2).\n\n"
     "Una conferma con il log allegato viene inviata a %3; è la ricevuta ufficiale. "
     "Se non arriva, controlla la cartella dello spam."},

    // cantons worked, canton book
    {"Swiss XMAS cantons ...",
     "Swiss-XMAS-Kantone ...",
     "Cantons du Swiss XMAS ...",
     "Cantoni dello Swiss XMAS ..."},
    {"Swiss XMAS cantons",
     "Swiss-XMAS-Kantone",
     "Cantons du Swiss XMAS",
     "Cantoni dello Swiss XMAS"},
    {"Cantons", "Kantone", "Cantons", "Cantoni"},
    {"Not yet worked on %1: %2\nClick for the details.",
     "Noch nicht gearbeitet auf %1: %2\nKlicke für die Einzelheiten.",
     "Pas encore contactés sur %1 : %2\nClique pour le détail.",
     "Non ancora collegati su %1: %2\nClicca per i dettagli."},
    {"Today (UTC): %1 QSOs × %2 multipliers = %3 points",
     "Heute (UTC): %1 QSOs × %2 Multiplikatoren = %3 Punkte",
     "Aujourd'hui (UTC) : %1 QSO × %2 multiplicateurs = %3 points",
     "Oggi (UTC): %1 QSO × %2 moltiplicatori = %3 punti"},
    {"Each contest day counts on its own. A canton counts once per band, "
     "a station once per band in FT4 or FT8.",
     "Jeder Contest-Tag zählt für sich. Ein Kanton zählt einmal pro Band, "
     "eine Station einmal pro Band in FT4 oder FT8.",
     "Chaque jour de concours compte séparément. Un canton compte une fois par bande, "
     "une station une fois par bande, en FT4 ou en FT8.",
     "Ogni giorno di contest conta a sé. Un cantone conta una volta per banda, "
     "una stazione una volta per banda in FT4 o FT8."},
    {"Canton", "Kanton", "Canton", "Cantone"},
    {"Stations to call on %1",
     "Stationen zum Anrufen auf %1",
     "Stations à appeler sur %1",
     "Stazioni da chiamare su %1"},
    {"Canton book: %1 stations, learned from the exchanges heard on the band.",
     "Kantonsbuch: %1 Stationen, gelernt aus den auf dem Band gehörten Kontrollgruppen.",
     "Carnet de cantons : %1 stations, apprises des échanges entendus sur la bande.",
     "Libro dei cantoni: %1 stazioni, apprese dagli scambi ascoltati in banda."},

    // period parity
    {"Swiss XMAS: listen to own Tx period after 3 unanswered CQs",
     "Swiss XMAS: nach 3 unbeantworteten CQ in der eigenen Sendeperiode hören",
     "Swiss XMAS : écouter sa propre période d'émission après 3 CQ sans réponse",
     "Swiss XMAS: ascoltare il proprio periodo di trasmissione dopo 3 CQ senza risposta"},
    {"Swiss XMAS: listening in own Tx period",
     "Swiss XMAS: Hören in der eigenen Sendeperiode",
     "Swiss XMAS : écoute de la propre période d'émission",
     "Swiss XMAS: ascolto nel proprio periodo di trasmissione"},
    {"Change Tx period?", "Sendeperiode wechseln?", "Changer de période ?", "Cambiare periodo?"},
    {"More stations call CQ in your own Tx period: they cannot hear your CQs. "
     "Click to transmit in the other period.",
     "Mehr Stationen rufen CQ in deiner eigenen Sendeperiode: Sie hören deine CQ nicht. "
     "Klicke, um in der anderen Periode zu senden.",
     "Plus de stations appellent CQ dans ta propre période d'émission : elles n'entendent pas tes CQ. "
     "Clique pour émettre dans l'autre période.",
     "Più stazioni chiamano CQ nel tuo stesso periodo di trasmissione: non sentono i tuoi CQ. "
     "Clicca per trasmettere nell'altro periodo."},
    {"even", "geraden", "paires", "pari"},
    {"odd", "ungeraden", "impaires", "dispari"},
    {"You transmit in the %1 periods. Stations calling CQ in the last 5 minutes, "
     "not yet worked on %2: %3 %4 (%5 new multipliers), %6 %7 (%8 new multipliers).",
     "Du sendest in den %1 Perioden. Stationen, die in den letzten 5 Minuten CQ riefen "
     "und auf %2 noch nicht gearbeitet sind: %3 %4 (%5 neue Multiplikatoren), %6 %7 (%8 neue Multiplikatoren).",
     "Tu émets dans les périodes %1. Stations ayant appelé CQ ces 5 dernières minutes, "
     "pas encore contactées sur %2 : %3 %4 (%5 nouveaux multiplicateurs), %6 %7 (%8 nouveaux multiplicateurs).",
     "Trasmetti nei periodi %1. Stazioni che hanno chiamato CQ negli ultimi 5 minuti, "
     "non ancora collegate su %2: %3 %4 (%5 nuovi moltiplicatori), %6 %7 (%8 nuovi moltiplicatori)."},
    {"Change Tx period: most of them cannot hear your CQs.",
     "Sendeperiode wechseln: Die meisten hören deine CQ nicht.",
     "Change de période d'émission : la plupart n'entendent pas tes CQ.",
     "Cambia periodo di trasmissione: la maggior parte non sente i tuoi CQ."},
    {"<i>Italics</i>: heard in your own Tx period, so not heard while you call CQ.",
     "<i>Kursiv</i>: in deiner eigenen Sendeperiode gehört, also nicht hörbar, während du CQ rufst.",
     "<i>Italique</i> : entendue dans ta propre période d'émission, donc inaudible pendant tes CQ.",
     "<i>Corsivo</i>: sentita nel tuo stesso periodo di trasmissione, quindi non udibile mentre chiami CQ."},

    // Best S+P
    {"Best S+P: chain automatically",
     "Best S+P: automatisch weitermachen",
     "Best S+P : enchaîner automatiquement",
     "Best S+P: concatenare automaticamente"},
    {"Keep Tx on: call CQ whenever not calling a station",
     "Tx immer an: CQ rufen, solange keine Station gerufen wird",
     "Tx toujours actif : appeler CQ quand aucune station n'est appelée",
     "Tx sempre attivo: chiamare CQ quando non si chiama nessuna stazione"},
    {"Tx kept on: calling CQ",
     "Tx bleibt an: CQ",
     "Tx maintenu : appel CQ",
     "Tx mantenuto: chiamata CQ"},
    {"%1 is working %2: stopped calling",
     "%1 arbeitet mit %2: Anruf beendet",
     "%1 travaille avec %2 : appel abandonné",
     "%1 lavora con %2: chiamata interrotta"},
    {"%1 did not answer: stopped calling",
     "%1 hat nicht geantwortet: Anruf beendet",
     "%1 n'a pas répondu : appel abandonné",
     "%1 non ha risposto: chiamata interrotta"},
    {"Best S+P: %1 (score %2)",
     "Best S+P: %1 (Wert %2)",
     "Best S+P : %1 (score %2)",
     "Best S+P: %1 (punteggio %2)"},

    // QSO log window, QRZ.com
    {"QSO log ...",
     "QSO-Log ...",
     "Log des QSO ...",
     "Log dei QSO ..."},
    {"QSO log",
     "QSO-Log",
     "Log des QSO",
     "Log dei QSO"},
    {"Send to QRZ.com",
     "An QRZ.com senden",
     "Envoyer à QRZ.com",
     "Invia a QRZ.com"},
    {"Date",
     "Datum",
     "Date",
     "Data"},
    {"Call",
     "Rufzeichen",
     "Indicatif",
     "Nominativo"},
    {"Sent",
     "Gesendet",
     "Envoyé",
     "Inviato"},
    {"Rcvd",
     "Empfangen",
     "Reçu",
     "Ricevuto"},
    {"Grid",
     "Locator",
     "Locator",
     "Locatore"},
    {"Name",
     "Name",
     "Nom",
     "Nome"},
    {"Search: call, date, band, mode, grid ...",
     "Suchen: Rufzeichen, Datum, Band, Mode, Locator ...",
     "Rechercher : indicatif, date, bande, mode, locator ...",
     "Cerca: nominativo, data, banda, modo, locatore ..."},
    {"Reload",
     "Neu laden",
     "Recharger",
     "Ricarica"},
    {"Export ADIF ...",
     "ADIF exportieren ...",
     "Exporter en ADIF ...",
     "Esporta ADIF ..."},
    {"QRZ.com settings ...",
     "QRZ.com-Einstellungen ...",
     "Réglages QRZ.com ...",
     "Impostazioni QRZ.com ..."},
    {"The selected QSOs, or all QSOs shown. Without a QRZ.com subscription, import this file on QRZ.com (My Logbook > Settings > Import).",
     "Die markierten QSOs, sonst alle angezeigten. Ohne QRZ.com-Abo diese Datei auf QRZ.com importieren (My Logbook > Settings > Import).",
     "Les QSO sélectionnés, sinon tous ceux affichés. Sans abonnement QRZ.com, importe ce fichier sur QRZ.com (My Logbook > Settings > Import).",
     "I QSO selezionati, altrimenti tutti quelli mostrati. Senza abbonamento QRZ.com, importa questo file su QRZ.com (My Logbook > Settings > Import)."},
    {"The selected QSOs, or all QSOs shown, not yet in the QRZ.com logbook. Needs the API key of the logbook and a QRZ.com subscription at the XML level or higher.",
     "Die markierten QSOs, sonst alle angezeigten, die noch nicht im QRZ.com-Logbuch sind. Braucht den API-Schlüssel des Logbuchs und ein QRZ.com-Abo ab Stufe XML.",
     "Les QSO sélectionnés, sinon tous ceux affichés, pas encore dans le logbook QRZ.com. Nécessite la clé API du logbook et un abonnement QRZ.com de niveau XML ou supérieur.",
     "I QSO selezionati, altrimenti tutti quelli mostrati, non ancora nel logbook QRZ.com. Richiede la chiave API del logbook e un abbonamento QRZ.com di livello XML o superiore."},
    {"QRZ.com: %1",
     "QRZ.com: %1",
     "QRZ.com : %1",
     "QRZ.com: %1"},
    {"QRZ.com: %1 sent",
     "QRZ.com: %1 gesendet",
     "QRZ.com : %1 envoyé",
     "QRZ.com: %1 inviato"},
    {"Cannot read %1",
     "Kann %1 nicht lesen",
     "Impossible de lire %1",
     "Impossibile leggere %1"},
    {"Cannot write %1",
     "Kann %1 nicht schreiben",
     "Impossible d'écrire %1",
     "Impossibile scrivere %1"},
    {"%1 QSOs exported to %2",
     "%1 QSOs exportiert nach %2",
     "%1 QSO exportés dans %2",
     "%1 QSO esportati in %2"},
    {"These QSOs are already in the QRZ.com logbook.",
     "Diese QSOs sind schon im QRZ.com-Logbuch.",
     "Ces QSO sont déjà dans le logbook QRZ.com.",
     "Questi QSO sono già nel logbook QRZ.com."},
    {"Send %1 QSOs to the QRZ.com logbook?",
     "%1 QSOs an das QRZ.com-Logbuch senden?",
     "Envoyer %1 QSO au logbook QRZ.com ?",
     "Inviare %1 QSO al logbook QRZ.com?"},
    {"Send every logged QSO automatically",
     "Jedes geloggte QSO automatisch senden",
     "Envoyer automatiquement chaque QSO enregistré",
     "Invia automaticamente ogni QSO registrato"},
    {"The API key of your logbook is on QRZ.com under My Logbook > Settings. QRZ.com allows the API only with a subscription at the XML level or higher; without one, use Export ADIF and import the file on QRZ.com.",
     "Den API-Schlüssel deines Logbuchs findest du auf QRZ.com unter My Logbook > Settings. QRZ.com erlaubt die API nur mit einem Abo ab Stufe XML; ohne Abo ADIF exportieren und die Datei auf QRZ.com importieren.",
     "La clé API de ton logbook se trouve sur QRZ.com sous My Logbook > Settings. QRZ.com n'autorise l'API qu'avec un abonnement de niveau XML ou supérieur ; sans abonnement, utilise Exporter en ADIF et importe le fichier sur QRZ.com.",
     "La chiave API del tuo logbook è su QRZ.com in My Logbook > Settings. QRZ.com consente l'API solo con un abbonamento di livello XML o superiore; senza, usa Esporta ADIF e importa il file su QRZ.com."},
    {"QRZ.com logbook API key",
     "API-Schlüssel des QRZ.com-Logbuchs",
     "Clé API du logbook QRZ.com",
     "Chiave API del logbook QRZ.com"},
    {"%1 QSOs shown of %2, %3 in the QRZ.com logbook",
     "%1 von %2 QSOs angezeigt, %3 im QRZ.com-Logbuch",
     "%1 QSO affichés sur %2, %3 dans le logbook QRZ.com",
     "%1 QSO mostrati su %2, %3 nel logbook QRZ.com"},
    {"sending %1 ...",
     "sende %1 ...",
     "envoi de %1 ...",
     "invio di %1 ..."},
  };

  // Until the operator chooses: the Windows language if it is one of the
  // four, German otherwise. Looked up on first use, once Qt is running.
  swiss::Language system_default ()
  {
    switch (QLocale::system ().language ())
      {
      case QLocale::French: return swiss::Language::French;
      case QLocale::Italian: return swiss::Language::Italian;
      case QLocale::English: return swiss::Language::English;
      default: return swiss::Language::German;
      }
  }

  bool chosen {false};
  swiss::Language current {swiss::Language::German};

  QHash<QString, Entry const *> const& index ()
  {
    static QHash<QString, Entry const *> const map = [] {
      QHash<QString, Entry const *> m;
      for (auto const& e : entries) m.insert (QString::fromUtf8 (e.english), &e);
      return m;
    } ();
    return map;
  }

  char const * code (swiss::Language l)
  {
    switch (l)
      {
      case swiss::Language::French: return "fr";
      case swiss::Language::Italian: return "it";
      case swiss::Language::English: return "en";
      default: return "de";
      }
  }
}

namespace swiss
{
  QList<Language> languages ()
  {
    return {Language::German, Language::French, Language::Italian, Language::English};
  }

  QString name (Language l)
  {
    switch (l)
      {
      case Language::French: return QString::fromUtf8 ("Français");
      case Language::Italian: return "Italiano";
      case Language::English: return "English";
      default: return "Deutsch";
      }
  }

  Language language ()
  {
    return chosen ? current : system_default ();
  }

  void set_language (Language l)
  {
    current = l;
    chosen = true;
  }

  QLocale locale ()
  {
    switch (language ())
      {
      case Language::French: return QLocale {"fr_CH"};
      case Language::Italian: return QLocale {"it_CH"};
      case Language::English: return QLocale {"en_GB"};
      default: return QLocale {"de_CH"};
      }
  }

  void load_language (QSettings * settings)
  {
    auto const& stored = settings->value ("Swiss/Language").toString ();
    for (auto l : languages ())
      {
        if (stored == code (l)) set_language (l);
      }
  }

  void save_language (QSettings * settings)
  {
    settings->setValue ("Swiss/Language", code (language ()));
  }

  QString t (char const * english)
  {
    auto const& key = QString::fromUtf8 (english);
    auto const& e = index ().value (key);
    if (!e) return key;
    switch (language ())
      {
      case Language::German: return QString::fromUtf8 (e->german);
      case Language::French: return QString::fromUtf8 (e->french);
      case Language::Italian: return QString::fromUtf8 (e->italian);
      default: return key;
      }
  }
}
