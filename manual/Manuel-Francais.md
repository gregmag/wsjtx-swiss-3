# WSJT-SWISS 3 – Manuel

WSJT-SWISS 3 est une édition de [WSJT-X](https://wsjt.sourceforge.io/wsjtx.html) 3.0.2 pour le **Swiss XMAS Contest** de l'USKA. Pendant un QSO du concours, les stations échangent leur canton, p. ex. **ZH** ou **BE**. WSJT-SWISS 3 enregistre les QSO, crée le log Cabrillo et l'envoie directement à l'USKA.

Règlement du concours : https://uska.ch/contest/schweizer-contest-kw/

**Important :**

- WSJT-SWISS 3 s'installe **à côté** de ton WSJT-X habituel. Ton WSJT-X et ses réglages ne sont pas modifiés.
- Les indicatifs avec suffixe (/P, /M, etc.) et les indicatifs avec quatre lettres après le chiffre (p. ex. HB9HSLU) ne fonctionnent pas dans le concours.
- Seul WSJT-SWISS 3 affiche correctement les cantons ; tes correspondants ont donc aussi besoin de WSJT-SWISS 3.

---

## 1. Téléchargement

**[⬇ Télécharger WSJT-SWISS 3 pour Windows](https://github.com/gregmag/wsjtx-swiss-3/releases/download/v3.0.2-swiss5/wsjtx-3.0.2-swiss5-win64.exe)** (version 3.0.2-swiss5, fichier `wsjtx-3.0.2-swiss5-win64.exe`)

Les versions précédentes se trouvent sur la [page Releases](https://github.com/gregmag/wsjtx-swiss-3/releases).

Le navigateur ou l'antivirus peut avertir au sujet d'un installateur inconnu. Vérifie qu'il provient de la page Releases du projet et correspond à la version souhaitée avant de le conserver ou de l'exécuter.

- **Chrome :** cliquer sur « Conserver » ou, dans « Téléchargements », choisir « Conserver le fichier dangereux ».
- **Edge :** « Conserver » → « Afficher plus » → « Conserver quand même ».

## 2. Installation

1. Lancer l'installateur.
2. Si « Windows a protégé votre ordinateur » (SmartScreen) apparaît, vérifier la source et la version. **Informations complémentaires** affiche les détails ; **Exécuter quand même** permet ensuite de poursuivre l'installation si tu le souhaites.
3. WSJT-SWISS 3 est installé dans `C:\WSJTX-SWISS3`. Dans le menu Démarrer, il s'appelle **WSJT-SWISS 3**.

Après le concours, tu peux le supprimer sous **Paramètres Windows → Applications** (désinstaller « WSJT-SWISS 3 »).

## 3. Premier démarrage

### Reprendre les réglages

Au premier démarrage, WSJT-SWISS 3 demande s'il doit rechercher sur ton PC les réglages de WSJT-X ou d'une version précédente de WSJT-SWISS. Rien n'est recherché ni copié sans ta confirmation.

1. Cliquer sur **« Rechercher »**.
2. La liste montre tous les réglages trouvés, avec l'indicatif, le transceiver et la date de dernière utilisation. En dessous, tu vois les détails de l'entrée sélectionnée, p. ex. les cartes son et l'emplacement du fichier.
3. Sélectionner l'entrée que tu utilises pour ta station et cliquer sur **« Reprendre la sélection »**.

Les réglages sont copiés pour WSJT-SWISS 3 ; l'original reste inchangé. Avant d'émettre, vérifie les onglets **Radio** et **Audio** sous **File → Settings**.

Tu peux choisir la langue des fenêtres WSJT-SWISS (Deutsch, Français, Italiano, English) en haut de la fenêtre. Elle s'applique aussi aux autres messages de WSJT-SWISS. Le reste de l'interface de WSJT-X est en anglais.

### Choisir le canton

Ensuite, WSJT-SWISS 3 te demande ton canton. Il est transmis à chaque QSO du concours. Tu pourras le modifier plus tard sous **File → Settings → Advanced**.

Le mode Swiss XMAS est déjà activé (**File → Settings → Advanced → Special operating activity : Swiss XMAS**) et tu appelles « CQ XMAS ».

## 4. Trafic

1. Sous **Mode**, choisir **FT4**.
2. Choisir **3.580 MHz (80 m)** ou **7.055 MHz (40 m)** dans la liste des fréquences. Les deux entrées portent la description **Swiss**. Consulter l'annonce actuelle du concours.
3. Cliquer sur **Enable Tx** pour appeler CQ, ou double-cliquer sur une station pour lui répondre.

L'échange des cantons se fait automatiquement pendant le QSO :

```
Station A (ZH)                 Station B (BE)
──────────────────────────────────────────────
CQ XMAS HB9AAA JN47
                               HB9AAA HB9BBB 1A BE
HB9BBB HB9AAA R 1A ZH
                               HB9AAA HB9BBB RR73
```

Le « 1A » devant le canton fait partie du format des messages et n'a pas de signification.

Les QSO terminés sont inscrits automatiquement dans le log du concours, avec **599** et le canton comme report (p. ex. « 599 BE »). Le log du concours se trouve sous **View → Contest log**.

### Cantons, multiplicateurs et doublons

Le règlement de l'USKA compte un point par QSO et un multiplicateur par canton **et par bande** (80 m et 40 m). Une station ne compte qu'une fois par bande, en FT4 **ou** en FT8. Chaque journée est un concours à part.

WSJT-SWISS 3 en tient compte dans la Band Activity, en se basant sur le log du concours du jour et la bande en cours (et non sur le log ADIF de toutes les années) :

| Ligne de CQ | Signification |
|---|---|
| Magenta, `BE +MULT` | Canton pas encore contacté sur cette bande : nouveau multiplicateur, le QSO le plus rentable. |
| Turquoise, `BE` | Nouvelle station, canton déjà contacté sur cette bande. |
| Turquoise, `??` | Canton encore inconnu. |
| Grisé, `BE DUPE` | Déjà contactée sur cette bande aujourd'hui, en FT4 ou en FT8 : aucun point. |

Un CQ ne contient que le locator. Le canton vient du **carnet de cantons** : WSJT-SWISS 3 retient le canton que chaque station envoie dans les échanges entendus sur la bande (p. ex. `HB9AAA HB9BBB 1A BE` : HB9BBB est dans BE). Le carnet est conservé d'une journée et d'une année à l'autre (fichier `swiss_cantons.txt` dans le dossier des logs).

La barre d'état affiche `Cantons 80m 14/26 · 40m 9/26`. Un clic (ou **View → Cantons du Swiss XMAS ...**) ouvre le détail : les cantons contactés sur chaque bande, le score du jour, et pour chaque canton manquant sur la bande en cours, les stations connues de ce canton pas encore contactées sur cette bande. C'est utile pour décider de changer de bande : une station contactée sur 80 m compte à nouveau sur 40 m.

Le bouton **Best S+P** fonctionne en FT4 et en FT8 : armé pendant que tu appelles, il répond tout seul au CQ le plus rentable de la période, d'abord un nouveau multiplicateur, sinon une nouvelle station, jamais un doublon.

### Log des QSO et QRZ.com

**View → Log des QSO ...** affiche tous les QSO enregistrés (le log ADIF `wsjtx_log.adi`), du plus récent au plus ancien. Le champ de recherche filtre toutes les colonnes : indicatif, date, bande, mode, locator. Un clic sur un en-tête trie la colonne.

Les boutons agissent sur les QSO sélectionnés, ou sur tous ceux affichés si rien n'est sélectionné :

- **Exporter en ADIF ...** écrit un fichier ADIF. Sans abonnement QRZ.com, importe ce fichier sur QRZ.com (My Logbook → Settings → Import).
- **Envoyer à QRZ.com** envoie les QSO qui n'y sont pas encore. La colonne **QRZ** montre ✓ pour ceux qui y sont (y compris s'ils y étaient déjà), **!** en cas d'erreur (message en info-bulle).
- **Réglages QRZ.com ...** : la **clé API** de ton logbook (sur QRZ.com : My Logbook → Settings) et l'option **Envoyer automatiquement chaque QSO enregistré**.

QRZ.com n'autorise son API qu'aux logbooks dont le propriétaire a un abonnement de niveau XML ou supérieur. Sans abonnement, l'envoi est refusé : utilise l'export ADIF. La clé est enregistrée en clair dans le fichier de réglages, comme les autres réglages de WSJT-X.

### Best S+P : choisir le bon CQ

**Best S+P** fonctionne en FT4 et en FT8, en concours comme en trafic normal. Armé, il répond au CQ de la période qui offre le meilleur produit **valeur × chance** :

- **valeur** : nouveau multiplicateur ou nouveau DXCC d'abord, puis nouvelle zone ou nouveau locator, puis nouvelle station. En concours, un doublon ne vaut rien ; hors concours, une station déjà contactée garde une petite valeur ;
- **chance** : un signal fort compte plus qu'un signal faible (une station que tu reçois à −12 dB a environ une chance sur deux de t'entendre). Une station déjà appelée par d'autres (pile-up), occupée avec quelqu'un d'autre, ou appelée sans succès ces 5 dernières minutes, compte moins.

Le choix peut changer pendant la période, tant que ton émission n'a pas commencé. La barre d'état affiche la station retenue et son score.

**Abandon :** dès qu'on voit la station appelée travailler quelqu'un d'autre, l'appel s'arrête (« X travaille avec Y : appel abandonné »).

**Enchaînement** (View → **Best S+P : enchaîner automatiquement**, désactivé par défaut) : après chaque QSO, ou après 3 appels sans réponse, Best S+P se réarme tout seul et passe au meilleur CQ suivant, en activant l'émission. Reste devant la radio : l'esprit OM du règlement le demande.

### Périodes paires et impaires

Tu émets dans les périodes paires ou impaires (**Tx even/1st**) et tu reçois dans les autres. Pendant que tu appelles CQ, tu n'entends donc pas les stations qui émettent dans ta propre période, et elles ne t'entendent pas non plus.

- **Écoute de contrôle :** après 3 CQ de suite sans réponse, WSJT-SWISS 3 saute une émission pour écouter ta propre période. Une ligne « Swiss XMAS : écoute de la propre période d'émission » le signale dans la Band Activity. Les stations entendues apparaissent avec leurs couleurs habituelles, et **Best S+P** peut répondre à un nouveau multiplicateur. Tu peux désactiver cette écoute sous **View**.
- **Changer de période :** WSJT-SWISS 3 retient pendant 5 minutes dans quelle période chaque station émet. S'il y a nettement plus à gagner dans ta propre période (un nouveau multiplicateur compte double), la barre d'état affiche **Changer de période ?** en rouge. Un clic bascule **Tx even/1st**.
- Dans la fenêtre des cantons, les stations en *italique* émettent dans ta propre période : tu ne les entends pas pendant tes CQ.

### Deuxième journée du concours

Les deux journées numériques sont des concours distincts, avec des envois de logs distincts. Tu peux contacter à nouveau le deuxième jour les stations du premier jour.

Si tu démarres WSJT-SWISS 3 un nouveau jour et que le log du concours contient encore des QSO d'un jour précédent, le programme demande :

- **« Exporter d'abord ce log »** – enregistrer l'ancien log comme fichier Cabrillo (et l'envoyer), puis commencer avec un log vide.
- **« Commencer un nouveau log de concours »** – commencer tout de suite avec un log vide.
- **« Conserver le log »** – ne rien changer.

Dans tous les cas, les QSO restent dans ton fichier log ADIF (`wsjtx_log.adi`).

## 5. Envoyer le log

Respecte le délai d'envoi du règlement actuel du concours.

1. Vérifie **View → Contest log**, puis choisis **File → Envoyer le log à l'USKA …**.
2. Vérifie la date UTC du log actuel et les coordonnées préremplies. La première fois, complète ton nom, ton adresse et ton e-mail. Ces données sont mémorisées. L'indicatif provient de **Settings → General**.
3. Clique sur **Continuer**. Le programme crée automatiquement le fichier Cabrillo et ouvre la fenêtre d'envoi. Aucun export préalable ni choix de dossier n'est nécessaire.
4. Vérifie le nombre de QSO, le concours et l'e-mail de confirmation. Le concours numérique correspondant à une date de décembre est présélectionné s'il est proposé par le portail. Sinon, sélectionne le bon concours.
5. Lis la déclaration, coche **Je fais cette déclaration**, puis clique sur **Envoyer le log**.

L'USKA confirme la réception par e-mail avec le log joint. Vérifie le dossier de spam si la confirmation manque. Un log vide ne peut pas être envoyé. En cas d'avertissement, vérifie les détails avant de poursuivre ou d'annuler. Corrige un log rejeté dans l'application, puis recommence l'envoi.

Les fichiers générés restent dans le sous-dossier **Cabrillo** du dossier de logs WSJT-SWISS, dans un dossier distinct pour chaque tentative. **File → Open log directory** ouvre ce dossier. En cas de problème de connexion, utilise le fichier sur https://contestlog.uska.ch/submit. Si la réception est incertaine, vérifie d'abord tes e-mails avant de renvoyer le log.

**File → Export Cabrillo log …** permet toujours de créer une sauvegarde séparée. Après **Save**, choisis un nom de fichier `.cbr`. Le dialogue commence dans le dossier de logs et mémorise le dernier dossier d'export utilisé avec succès. Tu peux ensuite envoyer le fichier, ouvrir le site web ou choisir **Plus tard** pour conserver uniquement la copie locale.

## 6. Compatibilité

**New Call on Band** est activé dans le schéma par défaut sous **Settings → Colors**. Les choix enregistrés sont conservés lors d'un import ou d'une mise à jour. Si l'option est désactivée dans ton profil, coche-la ou utilise **Reset Highlighting** pour retrouver les réglages par défaut.

| Situation | Résultat |
|---|---|
| WSJT-SWISS 3 ↔ WSJT-SWISS 3 | Concours avec échange des cantons |
| WSJT-SWISS 3 ↔ WSJT-X | Les QSO normaux fonctionnent ; les cantons sont mal affichés |
| QSO FT4/FT8 normaux hors concours | Comme avec WSJT-X ; désactiver pour cela « Special operating activity » |

## 7. Fenêtres et captures d'écran

La [référence illustrée des fenêtres](Window-reference.md) décrit les dialogues de démarrage, tous les onglets Settings, le log, l'envoi, l'export et les affichages supplémentaires. Cette référence détaillée est en anglais, comme la plupart des libellés du programme. Les captures utilisent un profil de démonstration sans radio connectée.

| Fenêtre | Utilisation |
|---|---|
| First start / reprise des réglages | Choisir la langue, rechercher puis vérifier le profil à copier. |
| Swiss XMAS Contest | Choisir le canton, modifiable ensuite sous Advanced. |
| Fenêtre principale / Wide Graph | Décoder les stations, choisir la fréquence et effectuer les QSO ; le waterfall affiche les signaux. |
| Settings: General, Radio, Audio | Régler indicatif, locator, région, commande du transceiver et audio. |
| Settings: Tx Macros, Reporting | Préparer les messages libres et la journalisation automatique. |
| Settings: Frequencies, Colors | Gérer les fréquences et la mise en évidence des nouveaux indicatifs par bande. |
| Settings: Advanced, Alerts, Filters | Choisir Swiss XMAS et le canton, les alertes et les filtres. |
| Contest Log / Log QSO | Vérifier les contacts ou ajouter un QSO manuellement. |
| Nouvelle journée du concours | Sauvegarder l'ancien log, le conserver ou commencer une table vide. |
| Envoyer le log à l'USKA | Vérifier les données, générer le fichier automatiquement et confirmer la déclaration avant l'envoi. |
| Export Cabrillo | Enregistrer une copie supplémentaire ; inutile pour l'envoi normal. |
| Avertissement du portail / confirmation | Vérifier les erreurs ; l'e-mail avec le log joint constitue l'accusé de réception. |
| Astronomical Data, Echo/Fast Graph, Message Averaging | Outils pour d'autres modes, inutiles pour le concours Swiss FT4. |
| Fox Log, Active Stations, Message Creator, QSY Monitor | Outils DXpedition, liste de stations et changements de fréquence. |
| Palette Designer / couleurs | Personnaliser le waterfall et les couleurs des messages. |
| Configurations / Change Operator | Changer de configuration de station ou d'opérateur. |
| Choix de fichier, police ou couleur | Choisir l'élément indiqué par le titre ; Annuler abandonne le choix. |
| Download Samples, Equalization Tools, Help | Enregistrements d'exemple, étalonnage et informations du programme. |
| Erreurs et confirmations | Lire le chemin, le périphérique ou les données concernés avant de poursuivre. |
