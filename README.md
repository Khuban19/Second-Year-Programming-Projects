# Second-Year-Programming-Projects
# Second-Year Programming Projects (SFWRENG 2XC3)

An archive of coursework, assignments, labs, and team projects completed for **Software Engineering 2XC3** (Computer Systems & Low-Level Programming). Each directory preserves the full Git commit history, release tags, and exported GitHub metadata (`_github_metadata/`) from its original repository.

---

## Repository Index

| Project Directory | Description | Key Technologies & Concepts |
| :--- | :--- | :--- |
| **[`2xc3-ci-pipeline`](./2xc3-ci-pipeline)** | Automated build and test pipeline configured with GitHub Actions workflows. | C, `gcc`, `Makefile`, GitHub Actions CI/CD |
| **[`2xc3-c-basics-assignment`](./2xc3-c-basics-assignment)** | Command-line utility (`ic`) evaluating integers for palindrome and "good" number properties, complete with unit test scripts. | C, `gcc`, Modular Headers (`.c`/`.h`), `Makefile`, Bash Testing |
| **[`2xc3-bash-assignment`](./2xc3-bash-assignment)** | Shell scripting and text-processing utilities for parsing and analyzing structured datasets (`tennis_data`). | Bash, POSIX Shell, Linux CLI Tools (`grep`, `awk`, `sed`) |
| **[`2xc3-array-processing-assignment`](./2xc3-array-processing-assignment)** | Algorithmic array manipulation and puzzle-solving routines (`arrows`, `solver`) tested against multi-scale datasets. | C, Pointers, Dynamic Memory, Algorithm Optimization |
| **[`2xc3-labs`](./2xc3-labs)** | Weekly laboratory exercises covering Linux command-line workflows, Git version control, C debugging, and code coverage. | C, Bash, Git, `gdb`, `gcov`, `gprof` |
| **[`2xc3-team-assignment`](./2xc3-team-assignment)** | Collaborative group software engineering project (Group 15) built with modular solver, validation, and GUI components. | C, Team Git Workflows, Modular Architecture |

---

## Archive Structure & Metadata

Each project folder is self-contained and includes:

* **Source Code & Build Files:** Original `.c`, `.h`, `.sh`, `Makefile`, and `.github/workflows` files.
* **Preserved Commit History:** View the full isolated commit log for any individual project using:
  ```bash
  git log --oneline -- <folder-name>/
  ```
* **GitHub Metadata (`_github_metadata/`):** JSON exports of all original repository issues (`issues.json`), pull requests (`pull_requests.json`), and releases (`releases.json`).
* **Release Tags:** Original version tags are preserved with project-specific prefixes (view all via `git tag`).

