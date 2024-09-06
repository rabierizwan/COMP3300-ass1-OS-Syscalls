---
mark: 84

section_marks:
  ass1-q1: 42
  ass1-q2: 25
  ass1-q3: 17
---

# trace tests: 5/6

- test 1: passed.
- test 2: passed.
- test 3: passed.
- test 4: failed. Truncated argument list of exec()
- test 5: passed.
- test 6: passed. 

# ps tests: 5/6

- test 1: passed.
- test 2: passed.
- test 3: passed.
- test 4: passed.
- test 5: passed. 
- test 6: failed. Missing PPID for a process (process with pid 11 in this case). This was consistently observed in different runs of the same test. 

```
$ proctest2 6
Testing procinfo syscall
fork:  4 ->  5
fork:  4 ->  6
fork:  4 ->  7
fork:  4 ->  5
fork:  6 ->  9
fork:  9 -> 10
$ fork:  5 ->  8
fork:  5 -> 11
fork:  8 -> 13
fork:  8 -> 12
fork: 12 -> 14
fork: 12 -> 15
fork: 11 -> 16
fork: 16 -> 18
fork: 16 -> 19
fork: 11 -> 17

$ ps
PID     PPID    State   Name
1       -       S       init
2       1       S       sh
11      -       S       proctest2
4       1       RE      proctest2
5       4       S       proctest2
6       4       S       proctest2
7       4       RE      proctest2
8       5       S       proctest2
9       6       RE      proctest2
10      9       S       ls
12      8       S       proctest2
21      2       RN      ps
14      12      S       grep
15      12      S       cat
16      11      S       proctest2
18      16      S       grep
19      16      S       cat
```


# pstree tests: 5/6

- test 1: passed. 
- test 2: passed.
- test 3: passed. 
- test 4: passed. 
- test 5: passed. 
- test 6: failed. Parent-child relations inconsistent with what was output in `ps`. See for example the following test (which was part of the same test for the `ps` command above, so a correct implementation should show the same pid-ppid relations). 

```
$ pstree
PID     State   Name
1       S       init
2       S          \_ sh
22      RN          | \_ pstree
4       RE         \_ proctest2
5       S             \_ proctest2
8       S              | \_ proctest2
12      S              |    \_ proctest2
14      S              |       \_ grep
15      S              |       \_ cat
6       S             \_ proctest2
9       RE             | \_ proctest2
10      S              |    \_ ls
7       RE            \_ proctest2
```



