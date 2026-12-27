---
name: cp-solution-workflow
description: Use when the user provides a C++ competitive-programming solution and a problem link and asks to archive, document, or publish it in this repository.
---

# Competitive Programming Solution Workflow

Use this workflow in the `Competitive-programming` repository when the user supplies a C++ solution and its problem URL.

## Gather and inspect

1. Identify the provided source file or code and the problem URL. If either is missing or inaccessible, ask the user for it rather than guessing.
2. Read the problem page to confirm its official title, platform, constraints, and sample cases. Do not copy the problem statement into the repository.
3. Read the solution and reason about the implemented algorithm, correctness, and time/space complexity. Do not claim complexities or similar problems that are not supported by the code or repository.
4. Read the repository `README.md` and inspect topic folders and nearby solution headers before choosing a destination and filename.
5. Search for an existing submission with the same problem URL or ID. If one exists, do not overwrite it; show the existing path and ask whether the user wants to update it.

## Choose the destination

- Put the solution in the best-fitting existing topic folder, based on the core technique and the repository's organization.
- Use the official problem title as the `.cpp` filename, following nearby filename conventions and keeping the title recognizable.
- Do not create a new topic folder if an existing one is a reasonable fit. If there is no clear fit, ask the user before creating a folder.

## Add the header

Preserve the submitted solution's algorithm and coding style. Add or update the leading comment in the repository's established format:

```cpp
/**
 * Author: yassjd199
 * Problem: <problem URL>
 * Approach: <concise explanation of the implemented algorithm>
 *           <continuation line if needed>
 * Time complexity: <complexity>
 * Space complexity: <complexity>
 * Similar problems in this repo:
 * - <relative path or problem title> — <why it is related>
 */
```

Search this repository for similar solutions before filling in the final section. List only verified matches with a short reason; if none is strong, write `- No strong match found.` Do not invent problem links or claim a relationship based only on a shared topic.

## Verify and publish

1. Add the completed solution at the chosen path without changing the supplied source beyond the requested header and necessary fixes. If a correctness issue or compile failure requires changing the algorithm, explain it and ask before making a nontrivial change.
2. Compile the single file using the repository's documented GNU C++17 command (`g++ -std=gnu++17 -O2 -I Templates/Cpp ...`). Run available sample tests when practical; report any validation that could not be completed.
3. Check `git status` and stage only the new solution file. Never stage or revert unrelated user changes. If unrelated changes are already staged, stop before committing and ask the user to resolve the staged state.
4. Review the staged diff to confirm it contains only the intended solution.
5. Commit with a concise message and the required `Co-authored-by: Copilot <223556219+Copilot@users.noreply.github.com>` trailer.
6. Push the current branch to `origin`, setting its upstream if needed. Do not force-push. If the current branch is `main`, or pushing would publish unrelated commits, stop and ask before pushing.
7. Report the created file, validation result, commit, and push result. Surface authentication, network, or merge errors; do not claim success if the push fails.
