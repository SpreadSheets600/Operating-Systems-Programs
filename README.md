# OS Lab Archive

A maintained, Markdown-first record of Operating Systems laboratory work, commands, and reference material. Just the collection of practical work for Operating Systems Lab and exercises. Use this page as the starting point for the archive. It is also the repository README, so any update here appears on both GitHub and the published site.

## Session Index

The experiment and submission dates come from the photographed lab index. The archive links use this repository’s batch dates for existing sessions and the photographed experiment dates for new sessions.

| Experiment | Lab date | Submission date | Topic | Archive session |
| --- | --- | --- | --- | --- |
| 1 | 07-08-2026 | 14-08-2026 | Introduction and installation of Linux | [03-08-2026](03-08-2026/) |
| 2 | 14-08-2026 | 21-08-2026 | File handling and permissions | [10-08-2026](10-08-2026/) |
| 3 | 21-08-2026 | 28-08-2026 | Print Hello World | [17-08-2026](17-08-2026/) |
| 4 | 21-08-2026 | 28-08-2026 | Print Hello World eight times using `fork()` | [17-08-2026](17-08-2026/) |
| 5 | 21-08-2026 | 28-08-2026 | Process creation using `fork()` | [17-08-2026](17-08-2026/) |
| 6 | 28-08-2026 | 11-09-2026 | First Fit, Best Fit, and Worst Fit | [24-08-2026](24-08-2026/) |
| 7 | 11-09-2026 | 25-09-2026 | Users, groups, and file permissions | [11-09-2026](11-09-2026/) |
| 8 | 25-09-2026 | 09-10-2026 | Shell scripting with a menu-driven calculator | [28-09-2026](28-09-2026/) |
| 9 | 09-10-2026 | 23-11-2026 | Thread creation and race condition | [09-10-2026](09-10-2026/) |
| 10 | 09-10-2026 | 23-11-2026 | Display a calendar, check a leap year, and look up a user | [09-10-2026](09-10-2026/) |
| 11 | 23-11-2026 | 30-11-2026 | Menu to check and create files and directories | [23-11-2026](23-11-2026/) |
| 12 | 07-12-2026 | 07-12-2026 | Read and write through a pipe | [07-12-2026](07-12-2026/) |
| 13 | 07-12-2026 | 07-12-2026 | Check for root and display disk usage | [07-12-2026](07-12-2026/) |
| 14 | 07-12-2026 | 07-12-2026 | Back up long-listing output with system date and time | [07-12-2026](07-12-2026/) |

Additional material includes [zombie and orphan processes](14-09-2026/) and [classroom assignments](Classroom/).

## Video Index

- [Video 1 - Installation](https://www.youtube.com/watch?v=-zXqZQp5L58)
- [Video 2 - Linux File And Folder System](https://www.youtube.com/watch?v=XHfQkmfyHk0)

## PDF Library

### Notes

| PDF  | Preview | Source                                                                |
| ---- | ------- | --------------------------------------------------------------------- |
| Soon | Soon    | [Link](https://github.com/SpreadSheets600/Operating-Systems-Programs) |

### Questions

| PDF  | Preview | Source                                                                |
| ---- | ------- | --------------------------------------------------------------------- |
| Soon | Soon    | [Link](https://github.com/SpreadSheets600/Operating-Systems-Programs) |

## Writing A Practical

Use clear sections so each record is easy to scan:

1. Aim
2. Requirements
3. Procedure / commands / Code
4. Result

Use fenced code blocks for commands and output. The published site keeps every command line readable on desktop and mobile.

```bash
grep -R "TODO" .
git status --short
```

## Publish

This repository holds **content only** (Markdown + assets). The site
generator lives separately in
[markdown-archive-engine](https://github.com/SpreadSheets600/markdown-archive-engine);
GitHub Actions checks it out on every push to `main`, builds the site,
and publishes it to GitHub Pages.

To preview locally, clone the engine next to your content:

```bash
git clone https://github.com/SpreadSheets600/markdown-archive-engine .engine
cd .engine && npm install && npm run dev
```

The engine currently runs from `main` in CI (tagged releases available,
e.g. `v1`). Its documentation lives in the engine repo:
[README](https://github.com/SpreadSheets600/markdown-archive-engine#readme)
and [AGENTS.md](https://github.com/SpreadSheets600/markdown-archive-engine/blob/main/AGENTS.md),
a full playbook for AI coding agents working on this stack.
