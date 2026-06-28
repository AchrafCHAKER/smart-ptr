# Git Helper

Use this guide when you create a new project from this template and want to push
it to GitHub.

## 1. Check the Project State

From the project folder:

```bash
git status
```

If Git says the folder is not a repository yet, initialize it:

```bash
git init
```

## 2. Review Ignored Files

This template already ignores generated build and log files:

- `build/`
- `bin/`
- `obj/`
- `log/`
- `out`
- compiler outputs such as `*.o`, `*.gch`, and `*.exe`

That means you should commit the source files, scripts, CMake files, and docs,
but not generated build output.

## 3. Create the First Commit

```bash
git add .
git status
git commit -m "Initial commit"
```

If `git status` shows files you do not want to publish, add them to `.gitignore`
before committing.

## 4. Connect to GitHub

Create an empty repository on GitHub, then copy its repository URL.

For HTTPS:

```bash
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/YOUR_REPO.git
```

For SSH:

```bash
git branch -M main
git remote add origin git@github.com:YOUR_USERNAME/YOUR_REPO.git
```

Replace `YOUR_USERNAME/YOUR_REPO` with your real GitHub username and repository
name.

## 5. Push the Project

```bash
git push -u origin main
```

The `-u` option remembers `origin main`, so future pushes can usually be:

```bash
git push
```

## Common Fixes

### Remote Already Exists

If Git says `remote origin already exists`, update the URL:

```bash
git remote set-url origin https://github.com/YOUR_USERNAME/YOUR_REPO.git
git push -u origin main
```

Or, for SSH:

```bash
git remote set-url origin git@github.com:YOUR_USERNAME/YOUR_REPO.git
git push -u origin main
```

### GitHub Repository Is Not Empty

If you created the GitHub repository with a README, license, or `.gitignore`,
GitHub may reject the first push. Pull those files first, then push again:

```bash
git pull --rebase origin main
git push -u origin main
```

If there are conflicts, fix the files shown by Git, then continue:

```bash
git add .
git rebase --continue
git push -u origin main
```

### Authentication With HTTPS

GitHub does not accept account passwords for Git pushes over HTTPS. Use one of
these instead:

- GitHub CLI login: `gh auth login`
- A GitHub personal access token
- SSH keys with the SSH remote URL

## Daily Git Workflow

After the first push, a normal edit cycle looks like this:

```bash
git status
git add .
git commit -m "Describe your change"
git push
```

Useful commands:

```bash
git log --oneline --decorate --graph
git remote -v
git diff
git diff --staged
```

## Template Checklist

When creating a real project from this template:

1. Choose the new project name.
2. Create it with `./create_project.sh my_app ~/dev`.
3. Update this README with the real project name and purpose.
4. Build once with `./build_and_run.sh`.
5. Initialize Git if needed with `git init`.
6. Commit the clean starting point.
7. Connect the repository to GitHub.
8. Push with `git push -u origin main`.
