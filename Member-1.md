# Circuit Clash | Member 1 | Engine

This pack contains seven files including this guide. Use the four matching 7-file packs together. Extract this ZIP into the root of your local Git clone. The src folder belongs directly inside the clone. Merge directories if Windows asks. Check existing changes before replacing any file.

For an empty repository, upload this pack first. No separate Starter archive is needed. Use your own account. From the clone root on the default branch, run the following commands. If the repository already contains a project, use a feature branch and pull request instead of pushing directly.

```powershell
git add -- .gitattributes .gitignore Member-1.md src/core.cpp src/core.h src/solver.cpp tests/test.cpp
git diff --cached --stat
git commit -m "Integrate Circuit Clash Engine module"
git branch -M main
git push -u origin main
```

Ask the other three members to clone main and submit their branches. After all four parts are on main, run:

```powershell
git switch main
git pull --ff-only
.\bin\CircuitClash.exe
```

Review your assigned code and describe your own contribution and testing in the commit or pull request. After all four contributions, check REVIEW-1.md for the demonstration.
