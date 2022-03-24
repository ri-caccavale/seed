# seed
version 4.0

Clone the "seed" folder:
```
git clone https://github.com/ri-caccavale/seed.git
git commit -m "descriptive message"
```

Check the project:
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
