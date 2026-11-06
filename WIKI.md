# GitHub-Workflow – Spiderpod

Drei Branches, ein paar Befehle am Tag. Fertig.

Wichtig: `main` ist der stabile Branch (läuft am Spidey).
`test_main` ist der Sammel-Branch. `test_main`
ist NICHT der stabile Branch!

---

## Die drei Branches

 `feature/<name>` ->Eine Aufgabe (Feature, Fix, Docs)
 `test_main` ->Hier treffen sich alle Features (für allgemeine Tests)
 `main` -> Das wird am Spidey getestet und is dann irgendwann die Finale Abgabe

```
feature/<name>  --PR-->  test_main  --PR-->  main
                             ^                 |
                             +---- Rücksync ---+
```

Regeln:
1. Nie direkt auf `main` committen.
2. Feature-Branches immer von `test_main` starten.
3. Feature-PRs immer gegen `test_main`.

Release und Rücksync macht eine Person (siehe unten).

---

## Täglicher Ablauf

```bash
git switch test_main
git pull origin test_main
git switch -c feature/<name>

# Dateien ändern
git status
git add <datei>
git commit -m "Kurze Nachricht"
git push -u origin feature/<name>
```

Auf GitHub: Pull request -> New pull request
- Base: `test_main`  <-  Compare: `feature/<name>`
- "Create pull request" -> Review -> "Merge"

Nach dem Merge:
```bash
git switch test_main
git pull origin test_main
git branch -d feature/<name>
```

`git add .` nimmt alles mit, auch Müll (Build-Ordner, .env, Logs).
Ohne .gitignore lieber `git add <datei>` mit konkreten Dateien.

.gitignore werd ich für den Fall dass sich sachen ansammeln aufbaun.

---

## Release (nur eine Person)

Nur wenn's wirklich läuft.

```bash
# 1) testen (auf dem Spiderpod)
# 2) PR auf GitHub: Base main <- Compare test_main -> mergen
# 3) lokal aktualisieren:
git switch main && git pull origin main
# 4) Rücksync, damit test_main nicht auseinanderläuft:
git switch test_main && git pull origin test_main
git merge origin/main && git push origin test_main
```

---

## Merge-Konflikt

Entsteht, wenn zwei Leute dieselbe Stelle in einer Datei geändert haben.

Git schreibt in die Datei:
```
<<<<<<< HEAD
Code aus test_main
=======
Code aus dem anderen Branch
>>>>>>> feature/xyz
```

(xyz = Name des Branches, von dem gemergt wird)

1. Datei öffnen
2. Entscheiden, was drinbleiben soll
3. Alle drei Marker-Zeilen löschen (`<<<<<<<`, `=======`, `>>>>>>>`)
4. Speichern, dann:

```bash
git status
git add <datei>
git commit
git push origin HEAD
```

`git push origin HEAD` pusht immer den aktuellen Branch, egal wo man
gerade steht. Damit kann nichts versehentlich auf `test_main` landen.

Merge abbrechen:
```bash
git merge --abort
```

---

## Spickzettel

```
TÄGLICH:
  git switch test_main && git pull origin test_main
  git switch -c feature/<name>
  ... ändern ...
  git status
  git add <datei> && git commit -m "..." && git push -u origin feature/<name>
  -> GitHub: PR Base=test_main  <-  Compare=feature/<name>

AUFRÄUMEN nach Merge:
  git switch test_main && git pull
  git branch -d feature/<name>

KONFLIKT:
  Datei bearbeiten, Marker löschen
  git add <datei> && git commit && git push origin HEAD
  Abbrechen: git merge --abort

AUS DEM ADD RAUS:
  git restore --staged <datei>

RETTUNG:
  git status
  git reflog
```

---

## Tipps

- `git status` zeigt fast immer, was gerade los ist und was der
  nächste Schritt wäre.
- `git reflog` zeigt auch "verschwundene" Commits. Nichts ist wirklich
  verloren.
- Bei Unsicherheit lieber einmal zu viel fragen als `git reset --hard`
  ausprobieren.
- Vor jedem neuen Feature erst auf `test_main` und `git pull`. Das ist
  die häufigste Ursache für spätere Konflikte.
- Kleine Commits, klare Nachrichten.
- GitHub Desktop und VS Code können Branches, Commits und PRs auch per
  Klick. Die Konzepte bleiben gleich.
- In der ersten Woche einmal zusammen einen Mini-PR machen (z. B. Name
  in eine CONTRIBUTORS.md eintragen) und absichtlich einen Konflikt
  lösen. Danach sitzt der Ablauf.

---

## Git-Befehlsreferenz

```bash
# Einmalig
git clone https://github.com/lukaslct5/WS26_EBCOMM_Spiderbot/tree/test_main
cd REPO
git config user.name  "Dein Name"
git config user.email "deine@mail.com"

# Status
git status
git branch
git log --oneline -n 10
git diff

# Branch
git switch test_main
git switch -c feature/<name>
git branch -d feature/<name>

# Workflow
git switch test_main
git pull origin test_main
git switch -c feature/<name>
git status
git add <datei>
git commit -m "kurz was gemacht wurde"
git push -u origin feature/<name>

# Nach dem Merge
git switch test_main
git pull origin test_main
git branch -d feature/<name>

# Konflikt
git add <datei>
git commit
git push origin HEAD
git merge --abort

# Aus dem Add raus
git restore --staged <datei>

# Regeln
# 1. Nie direkt auf main committen.
# 2. Feature-Branch immer von test_main, PR immer gegen test_main.
# 3. Bei Unsicherheit: git status, dann fragen.
```
