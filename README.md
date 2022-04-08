# SEED
version 5.0

## SEED instructions
empty

## Github commands

Clone the "seed" folder:
```
git clone https://github.com/ri-caccavale/seed.git
git commit -m "descriptive message"
```

Pull the project, merging possible changes from the remote:
```
git pull
```

Check the project (only local changes):
```
git status
```

Push updated versions:
```
git add --all
git commit -m "descriptive message"
git push
```

Ignore folders: add to (or create) the file ".gitignore" and write the folders you want to ignore, if som files are still present in the status you can reset them:
```
git reset [name_of_file]
```

Remove unpushed commits (without llosing your current job):
```
git reset --soft HEAD~1
```
