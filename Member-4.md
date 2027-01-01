# Circuit Clash | Member 4 | UI

This pack contains seven files including this guide. Use the four matching 7-file packs together. Extract this ZIP into the root of your local Git clone. The src folder belongs directly inside the clone. Merge directories if Windows asks. Check existing changes before replacing any file.

Wait for Member 1 to land on main. Clone the shared repository, extract this pack into the clone root, and create your own branch as shown. If you already have a clone, switch to main and pull before extracting. Review your changes before committing. The prebuilt Windows executable is part of this pack. Verify that bin/CircuitClash.exe is staged.

```powershell
git switch -c review1/ui
git add -- Member-4.md Play.bat README.md bin/CircuitClash.exe run.ps1 src/draw.h src/ui.cpp
git diff --cached --stat
git commit -m "Integrate Circuit Clash UI module"
git push -u origin review1/ui
```

Open a pull request from your branch into main. The repository owner merges it. After all four parts are on main, run:

```powershell
git switch main
git pull --ff-only
.\bin\CircuitClash.exe
```

Review your assigned code and describe your own contribution and testing in the commit or pull request. After all four contributions, check REVIEW-1.md for the demonstration.
