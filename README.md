# Tournament Bracket Manager

A tournament manager written in C++ where the bracket is a binary tree. I first wrote it as a console program with hardcoded teams. Then I wanted to enter teams and results ourselves, so I added a web page that runs in the browser while the same C++ class still does all the work.

Made by ABDULLAH ILYAS

## The idea

The whole tournament is one binary tree:

```
                 Final (root)
                /            \
        Semi-final          Semi-final
        /        \          /        \
   Falcons    Warriors  Panthers    Lions
   (leaf)      (leaf)    (leaf)     (leaf)
```

- **Leaf nodes** are team slots. Each holds a team name and a rating.
- **Internal nodes** are matches. Each has a left and a right child, which are the two things feeding into it.
- **The root** is the final.

When a match is played, the winner is stored in that match node. The parent match then reads that winner as one of its two competitors. The winner of the root is the champion.

## What it can do

- Build a bracket from any number of teams. Uneven numbers work, and some teams get a bye.
- Record match results. A match can only be played once both of its sides are decided.
- Show an upset message when a lower-rated team beats a higher-rated one.
- Withdraw a team before it has played. Its opponent advances with a bye and the empty match is removed from the tree.
- Show a team's journey through the tournament, including the round where it was eliminated.
- Find where two teams could first meet in the bracket.
- Show tournament stats: number of teams, matches, rounds, byes, and a predicted champion based on ratings.
- List the bracket by level and the fixtures in the order they must be played.
- Reject bad input with clear error messages, such as duplicate teams, a winner who isn't in the match, or a match that isn't ready.

## How the code works

The browser cannot run C++, so the project has two parts that talk to each other:

```
Browser (HTML, CSS, JavaScript)  <--- requests --->  C++ server (server.cpp + tournament.h)
       the bracket you see                            the binary tree in memory
```

1. **`tournament.h`** contains the `Tournament` class: the tree, the nodes, and every operation. This is the original code and it was not changed.
2. **`server.cpp`** starts a small web server using the `cpp-httplib` library. Each button on the page calls one method of the class.
3. **`web/index.html`** draws the bracket and sends the user's actions to the server.

### Connecting the class to the page

Two things made this possible without rewriting the class:

- **Capturing the output.** Our class prints its messages with `cout`. The server temporarily redirects `cout` into a string while a method runs, then sends that text to the page. That is why the page shows the same messages and errors as the console version did.
- **Drawing the tree.** `printBracket()` prints the tree in preorder, with indentation. The server reads those lines and rebuilds the tree as JSON, so the page knows which node is a match, which is a team, and who the winners are.

The original `main()` is still inside `tournament.h`, but `server.cpp` renames it before including the file, so it never runs.

### The main operations

| Method | What it does |
|---|---|
| `createFinal(id)` | Creates the root node, which is the final |
| `splitMatch(id, left, right)` | Turns an empty slot into a match with two new feeder slots |
| `assignTeam(id, name, rating)` | Places a team in a leaf slot |
| `recordResult(id, winner)` | Stores the winner of a match and detects upsets |
| `withdrawTeam(name)` | Removes a team and its first match, and promotes the opponent |
| `teamJourney(name)` | Walks the tree upward from a team's leaf to the root |
| `firstMeeting(a, b)` | Finds the lowest common ancestor of two teams |
| `printMeasures()` | Counts teams, matches, rounds, and byes, and predicts a champion |

Most of these use recursion, since a tree is naturally recursive: a bracket is a match whose two children are smaller brackets.

### How a bracket is built from a list of teams

When you type a list of teams, the page builds the tree by repeatedly splitting a slot in two. The first half of the teams goes to the left feeder and the rest to the right, until each slot holds exactly one team. With an uneven number of teams, one side is shorter, and the teams on that side get a bye.

### Server routes

| Route | Method it calls |
|---|---|
| `GET /api/state` | `printBracket`, `checkReady`, `printMeasures`, `printFixtures`, `printLevels` |
| `POST /api/create` | `createFinal` |
| `POST /api/split` | `splitMatch` |
| `POST /api/team` | `assignTeam` |
| `POST /api/result` | `recordResult` |
| `POST /api/withdraw` | `withdrawTeam` |
| `POST /api/journey` | `teamJourney` |
| `POST /api/meeting` | `firstMeeting` |
| `POST /api/reset` | creates a new empty tournament |

## How to run it (Windows, Visual Studio)

1. Download or clone this repository.
2. Open **Developer Command Prompt for VS** and go to the project folder:
   ```
   cd path\to\folder
   ```
3. Compile (the first time takes a while because `httplib.h` is large):
   ```
   cl /std:c++17 /EHsc /O2 server.cpp
   ```
4. Start the server:
   ```
   server.exe
   ```
5. Open http://localhost:8081 in your browser.

Run `server.exe` from inside the project folder so it can find the `web` folder. To stop it, press Ctrl + C.

On Linux or macOS: `g++ -std=c++17 server.cpp -o server -pthread` and then `./server`.

## Files

- `tournament.h`: the Tournament class (binary tree and all logic)
- `server.cpp`: the web server that connects the class to the page
- `httplib.h`: the cpp-httplib library (MIT license), not written by us
- `web/index.html`: the user interface

## Limitations

- Team names can only contain letters, digits, spaces, hyphens, and underscores, up to 30 characters.
- The tournament is kept in memory, so it is lost when the server stops.
- It only runs on the computer where the program is started, so there is no live link.
- The server reads the output format of `printBracket()`, so changing that format would break the bracket drawing.

## What we learned

- A binary tree can model something real. Matches, rounds, and byes all come from the shape of the tree.
- Recursion makes tree operations short once the base case is clear.
- The lowest common ancestor answers "where could these two teams first meet?".
- Working code can get a new interface without being rewritten.
