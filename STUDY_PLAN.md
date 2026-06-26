# 2-Year Roadmap: Becoming a Solid Software Engineer

> **Goal:** Become an engineer who truly understands *data* — how it's
> structured, how it moves, and which algorithmic approach is best for each
> problem. The language (JavaScript) is just the tool. The craft is
> problem-solving.
>
> **Target:** Be ready to interview at top companies (Google included),
> while staying employable everywhere along the way.
>
> **Assumed effort:** ~10–15 focused hours/week. Adjust the timeline if you
> have more or less.

---

## Guiding Principles

1. **Understand, don't memorize.** For every data structure and algorithm,
   you should be able to explain *why* it works, its cost (time & space),
   and *when* to use it — not just recite code.
2. **Build while you learn.** Every phase ends with a project. Theory you
   never apply is theory you forget.
3. **Measure everything.** Learn to think in terms of **Big-O** from day one.
   "Does it work?" is the junior question. "How does it scale?" is the
   engineer's question.
4. **One language deep, then a second for breadth.** JavaScript first.
   Add Python in Year 2 for clean algorithm practice and Google-style prep.
5. **Practice retrieval.** Re-solve problems from memory days later. That's
   what makes knowledge stick.

---

## YEAR 1 — Foundations & Core Computer Science

### Phase 1 (Months 1–3): Programming Fundamentals in JavaScript
**Focus:** Learn to think like a programmer. The language is the vehicle.

- Variables, types, operators, conditionals, loops
- Functions, scope, closures
- Arrays and objects (your first data structures!)
- Error handling, debugging, reading documentation
- The browser console + Node.js to run code locally
- Git & GitHub basics — commit your work from day one

**Data focus:** How arrays and objects (hash maps) store data in memory.
Why looking up a key in an object is fast and scanning an array is slower.

**Project:** A command-line (Node.js) to-do manager that stores tasks in an
array of objects and supports add / list / complete / delete.

**Checkpoint:** You can write a 50-line program from scratch without copying.

---

### Phase 2 (Months 4–6): Big-O & Core Data Structures
**Focus:** This is the heart of what you said you want. Slow down here.

- **Complexity analysis:** Big-O, Big-Theta, time vs. space trade-offs
- **Linear structures:**
  - Arrays (static vs. dynamic) — cost of insert/delete/search
  - Linked lists (singly & doubly) — build one yourself
  - Stacks & Queues — and what real problems they solve
- **Hash tables:** how hashing works, collisions, why O(1) average lookup
- **Strings:** as arrays of characters; common manipulation patterns

**Method:** Implement each structure *from scratch* in JavaScript. Don't just
use the built-ins — build a `LinkedList` class, a `Stack`, a `HashTable`.
Building it is how you understand it.

**Project:** A browser URL-history simulator using a stack (back/forward),
or a "recently used" cache using a hash map + linked list.

**Checkpoint:** Given any small operation, you can state its Big-O instantly.

---

### Phase 3 (Months 7–9): Non-Linear Structures & Recursion
**Focus:** Trees and graphs — where data structures get powerful.

- **Recursion:** the mental model, base/recursive cases, the call stack
- **Trees:**
  - Binary trees, binary search trees (BST)
  - Tree traversals: in-order, pre-order, post-order, level-order (BFS)
  - Balanced trees (concept of AVL / red-black — understand *why*, not memorize)
  - Heaps & priority queues
- **Graphs:**
  - Representations: adjacency list vs. adjacency matrix
  - Traversals: Breadth-First Search (BFS), Depth-First Search (DFS)
  - When to model a problem as a graph (this is a superpower)

**Project:** A file-system explorer (tree) or a "friend recommendation" /
shortest-connection finder over a small social graph (BFS).

**Checkpoint:** You can traverse a tree and a graph from memory, both
iteratively and recursively.

---

### Phase 4 (Months 10–12): Core Algorithms + First Web App
**Focus:** The classic algorithmic toolkit, plus proof you can ship.

- **Sorting:** bubble/insertion (to understand), then merge sort & quicksort
  (to use). Understand *why* the good ones are O(n log n).
- **Searching:** linear vs. binary search; binary search on answers
- **Algorithmic paradigms (intro):**
  - Two pointers & sliding window
  - Recursion → divide and conquer
  - Greedy algorithms (and when they fail)
- **Web foundations** (in parallel): HTML, CSS, the DOM, how the browser
  works, HTTP requests, JSON, talking to an API

**Project (portfolio piece #1):** A real interactive web app — e.g. a
data-driven dashboard that fetches from a public API, lets you search/sort/
filter the results, and visualizes them. This shows data skills *and* web
skills together.

**End-of-Year-1 checkpoint:**
- Solid on all core data structures and their costs
- Comfortable solving **LeetCode Easy** problems
- One deployed web project in your GitHub
- ~100 algorithm problems solved total

---

## YEAR 2 — Mastery, Systems & Interview Readiness

### Phase 5 (Months 13–15): Advanced Algorithms & Patterns
**Focus:** The techniques that separate good engineers in interviews.

- **Dynamic programming:** the single most important advanced topic
  (memoization → tabulation; classic problems: knapsack, LCS, coin change)
- **Backtracking:** permutations, combinations, constraint problems
- **Advanced graphs:** Dijkstra (shortest path), topological sort,
  union-find, minimum spanning tree (concepts)
- **Bit manipulation** basics
- **Pattern recognition:** learn to map a new problem to a known pattern —
  this is the real interview skill

**Add Python here.** Re-implement your favorite algorithms in Python. Its
concise syntax makes algorithm practice cleaner and it's a common interview
language at Google.

**Practice:** Move to **LeetCode Medium**. Target ~150 problems this phase,
grouped *by pattern*, not at random.

---

### Phase 6 (Months 16–18): Databases & How Data Really Lives
**Focus:** Real-world data — beyond in-memory structures.

- **Relational databases (SQL):** tables, keys, relationships, JOINs
- **Query thinking:** indexing (it's a B-tree!), why queries get slow
- **NoSQL:** key-value, document stores — when and why
- **Data modeling:** designing schemas for real applications
- **Backend basics:** Node.js + Express, building a REST API, CRUD,
  connecting an app to a database
- **Caching** and why it matters (ties back to hash maps!)

**Project (portfolio piece #2):** A full-stack app — frontend + backend API +
database. E.g. a mini social app, a bookmarking tool, or an inventory system.
Now you've handled data at every layer: in memory, over the network, on disk.

---

### Phase 7 (Months 19–21): Systems, Quality & How Real Engineers Work
**Focus:** Engineering, not just coding.

- **Operating systems concepts:** processes vs. threads, memory, concurrency
  (enough to reason about performance)
- **How the internet works:** DNS, TCP/IP, HTTP(S), client-server, APIs
- **System design (intro):** load balancing, caching layers, databases at
  scale, designing something like a URL shortener or news feed
- **Software craft:** testing (unit/integration), clean code, code review,
  working with a real codebase, reading other people's code
- **Tooling:** deeper Git (branches, PRs, rebasing), CI basics

**Project (portfolio piece #3):** Contribute to an **open-source** project,
or build something with tests, CI, and a clean architecture. This proves you
can work like a professional, not just a student.

---

### Phase 8 (Months 22–24): Interview Prep & Applying
**Focus:** Convert skill into offers.

- **Algorithms:** ~200–300 total problems solved; comfortable with Medium,
  attempting Hard. Practice **out loud**, explaining your thinking.
- **Mock interviews:** Pramp, interviewing.io, or peers. Simulate real
  pressure. Learn to communicate while you code.
- **System design** review for the level you're targeting.
- **Behavioral prep:** STAR-method stories about your projects.
- **Resume & GitHub polish:** 3 strong projects, clean READMEs, pinned repos.
- **Apply broadly:** Google *and* many other companies. Each interview is
  practice. Re-applying to Google later is normal and expected.

**Final checkpoint:**
- Can solve most LeetCode Mediums in ~30 min, explaining as you go
- Can design a basic scalable system and discuss trade-offs
- 3 portfolio projects spanning frontend, backend, and data
- Interview-ready for a junior/new-grad software engineering role

---

## How to Stay on Track

- **Daily:** 1+ hour, even if small. Consistency > intensity.
- **Weekly:** 1 algorithm-practice session minimum; review what you learned.
- **Monthly:** Re-solve old problems from memory. Update this file with notes
  on what clicked and what didn't.
- **Per phase:** Don't move on until you hit the checkpoint. Depth matters
  more than speed — that's exactly the engineer you said you want to be.

---

## A Note on Google

Google is a *target*, not a deadline. The skills in this roadmap make you
hireable at thousands of great companies. Many engineers join Google after
1–3 years of experience elsewhere — that's a completely normal, often easier
path. Build the skills, build real things, and the doors open.

> The engineer who understands data deeply and chooses the right approach
> will always be valuable — at Google or anywhere.

---

*Last updated: 2026-06-26 · Revisit and adjust this plan as you grow.*
