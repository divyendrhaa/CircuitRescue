# Circuit Clash | Member 2 | Duel

This pack contains seven files including this guide. Use the four matching 7-file packs together. Extract this ZIP into the root of your local Git clone. The src folder belongs directly inside the clone. Merge directories if Windows asks. Check existing changes before replacing any file.

Wait for Member 1 to land on main. Clone the shared repository, extract this pack into the clone root, and create your own branch as shown. If you already have a clone, switch to main and pull before extracting. Review your changes before committing. 

```powershell
git switch -c review1/duel
git add -- Member-2.md build.ps1 src/history.h src/main.cpp src/match.h src/report.cpp src/ui.h
git diff --cached --stat
git commit -m "Integrate Circuit Clash Duel module"
git push -u origin review1/duel
```

Open a pull request from your branch into main. The repository owner merges it. After all four parts are on main, run:

```powershell
git switch main
git pull --ff-only
.\bin\CircuitClash.exe
```

Review your assigned code and describe your own contribution and testing in the commit or pull request. After all four contributions, check REVIEW-1.md for the demonstration.
