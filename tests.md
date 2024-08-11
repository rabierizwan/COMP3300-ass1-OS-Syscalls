# Sample outputs from tests

Each test is launched right after the OS finishes booting and the shell is launched. After each test is done, the OS is restarted before the next test.

Note that you may observe different process IDs, but the parent-child relations between processes should remain the same across different runs of the same test.

# tracetest

There are six tests for testing the trace syscall. The binary `tracetest`, when not given any argument, will run all six tests, as exemplified below. You also have the option of running individual test, e.g., `tracetest 1` will run only the first test. See the source code (`./xv6/tracetest.c`) for further details of each test. 


```
$ tracetest
Running all tests...

test 1
==================
Description: 
opening and closing an existing file ('echo')
and a non-existing file ('doesnotexist') 
3: syscall open("echo",0)
3: syscall open -> 3
3: syscall close(3)
3: syscall close -> 0
3: syscall open("doesnotexist",0)
3: syscall open -> -1
==================

test 2
==================
Description: 
creating 10 new files, named a0 to a11, with mode=514 (O_CREATE|O_RDWR)
3: syscall open("a0",514)
3: syscall open -> 3
3: syscall open("a1",514)
3: syscall open -> 4
3: syscall open("a2",514)
3: syscall open -> 5
3: syscall open("a3",514)
3: syscall open -> 6
3: syscall open("a4",514)
3: syscall open -> 7
3: syscall open("a5",514)
3: syscall open -> 8
3: syscall open("a6",514)
3: syscall open -> 9
3: syscall open("a7",514)
3: syscall open -> 10
3: syscall open("a8",514)
3: syscall open -> 11
3: syscall open("a9",514)
3: syscall open -> 12
3: syscall close(3)
3: syscall close -> 0
3: syscall close(4)
3: syscall close -> 0
3: syscall close(5)
3: syscall close -> 0
3: syscall close(6)
3: syscall close -> 0
3: syscall close(7)
3: syscall close -> 0
3: syscall close(8)
3: syscall close -> 0
3: syscall close(9)
3: syscall close -> 0
3: syscall close(10)
3: syscall close -> 0
3: syscall close(11)
3: syscall close -> 0
3: syscall close(12)
3: syscall close -> 0
==================

test 3
=======================
Description:
Writing two strings (str1, str2) to a file, and read the file to a buffer (buf).
str1 address: 0xF3B
str2 address: 0xF5A
buf  address: 0x3F90
3: syscall open("small",514)
3: syscall open -> 3
3: syscall write(3, f3b, 10)
3: syscall write -> 10
3: syscall write(3, f5a, 10)
3: syscall write -> 10
3: syscall close(3)
3: syscall close -> 0
3: syscall open("small",0)
3: syscall open -> 3
3: syscall read(3, 3f90, 20)
3: syscall read -> 20
3: syscall close(3)
3: syscall close -> 0
=======================

test 4
=======================
Description:
exec an echo command ('echo one two three') in a child process.
3: syscall fork -> 4
4: syscall exec("echo",["echo","one","two","three"])
4: syscall exec -> 0
3: syscall wait -> 4
=======================

test 5
=======================
Description:
exec a command ('wc README') in a child process,
and tracing open/close/read/write3: syscall fork -> 5
5: syscall close(1)
5: syscall close -> 0
5: syscall exec("wc",["wc","README"])
5: syscall exec -> 0
5: syscall open("README",0)
5: syscall open -> 1
5: syscall read(1, c00, 512)
5: syscall read -> 512
5: syscall read(1, c00, 512)
5: syscall read -> 512
5: syscall read(1, c00, 512)
5: syscall read -> 512
5: syscall read(1, c00, 512)
5: syscall read -> 512
5: syscall read(1, c00, 512)
5: syscall read -> 238
5: syscall read(1, c00, 512)
5: syscall read -> 0
5: syscall write(1, 2ebf, 1)
5: syscall write -> -1
5: syscall write(1, 2ebf, 1)
5: syscall write -> -1
5: syscall write(1, 2f1f, 1)
5: syscall write -> -1
5: syscall write(1, 2ebf, 1)
5: syscall write -> -1
5: syscall write(1, 2ebf, 1)
5: syscall write -> -1
5: syscall write(1, 2ebf, 1)
5: syscall write -> -1
5: syscall write(1, 2f1f, 1)
5: syscall write -> -1
5: syscall write(1, 2ebf, 1)
5: syscall write -> -1
5: syscall write(1, 2ebf, 1)
5: syscall write -> -1
5: syscall write(1, 2ebf, 1)
5: syscall write -> -1
5: syscall write(1, 2ebf, 1)
5: syscall write -> -1
5: syscall write(1, 2f1f, 1)
5: syscall write -> -1
5: syscall write(1, 2f1f, 1)
5: syscall write -> -1
5: syscall write(1, 2f1f, 1)
5: syscall write -> -1
5: syscall write(1, 2f1f, 1)
5: syscall write -> -1
5: syscall write(1, 2f1f, 1)
5: syscall write -> -1
5: syscall write(1, 2f1f, 1)
5: syscall write -> -1
5: syscall write(1, 2f1f, 1)
5: syscall write -> -1
5: syscall write(1, 2f1f, 1)
5: syscall write -> -1
5: syscall close(1)
5: syscall close -> 0
3: syscall wait -> 5
=======================

test 6
=======================
Description:
exec two commands ('echo first' and 'echo second') in child processes
3: syscall fork -> 6
6: syscall exec("echo",["echo","second"])
6: syscall exec -> 0
3: syscall fork -> 7
3: syscall wait -> 6
7: syscall exec("echo",["echo","first"])
7: syscall exec -> 0
3: syscall wait -> 7
=======================
$ 
```

# proctest 

There are six tests for testing the procinfo syscall. Each test should be run separately to see the following output. 

For each test, run `proctest` first. This will produce a log of all the fork() calls. Then run the `ps` command to see if you have captured the parent IDs correctly. You can use the output of `proctest` to confirm. 
The last command to run is `pstree` -- if your implementation is correct, this should produce a forest representing the parent-child relationships of the processes. 


## Test 1

```
$ proctest 1
Testing procinfo syscall
fork:  4 ->  5
fork:  4 ->  6
fork:  4 ->  7
$ ps
PID     PPID    State   Name
1       -       S       init
2       1       S       sh
8       2       RN      ps
4       1       S       proctest
5       4       S       cat
6       4       S       wc
7       4       S       grep
$ pstree
PID     State   Name
1       S       init
4       S        \_ proctest
7       S        |   \_ grep
6       S        |   \_ wc
5       S        |   \_ cat
2       S        \_ sh
9       RN           \_ pstree
$ 
```

## Test 2

```
$ proctest 2
Testing procinfo syscall
fork:  4 ->  5
fork:  5 ->  6
 
$ ps
PID     PPID    State   Name
1       -       S       init
2       1       S       sh
6       5       Z       echo
4       1       S       proctest
5       4       S       proctest
8       2       RN      ps
$ pstree
PID     State   Name
1       S       init
4       S        \_ proctest
5       S        |   \_ proctest
6       Z        |       \_ echo
2       S        \_ sh
9       RN           \_ pstree
$ 
```


## Test 3

```
$ proctest 3
Testing procinfo syscall
fork:  4 ->  5
fork:  5 ->  6
$ ps
PID     PPID    State   Name
1       -       S       init
2       1       S       sh
7       2       RN      ps
4       1       RE      proctest
5       4       RE      proctest
6       5       Z       echo
$ pstree
PID     State   Name
1       S       init
4       RE       \_ proctest
5       RE       |   \_ proctest
6       Z        |       \_ echo
2       S        \_ sh
8       RN           \_ pstree
$ 
```

## Test 4

```
$ proctest 4
Testing procinfo syscall
fork:  4 ->  5
fork:  4 ->  6
fork:  4 ->  7
fork:  4 ->  8
fork:  4 ->  9
fork:  4 -> 10
fork:  4 -> 11
fork:  4 -> 12
fork:  4 -> 13
fork:  4 -> 14
$ ps
PID     PPID    State   Name
1       -       S       init
2       1       S       sh
11      4       Z       proctest
4       1       S       proctest
5       4       Z       proctest
6       4       Z       proctest
7       4       Z       proctest
8       4       Z       proctest
9       4       Z       proctest
10      4       Z       proctest
12      4       Z       proctest
13      4       Z       proctest
14      4       Z       proctest
16      2       RN      ps
$ pstree
PID     State   Name
1       S       init
4       S        \_ proctest
14      Z        |   \_ proctest
13      Z        |   \_ proctest
12      Z        |   \_ proctest
10      Z        |   \_ proctest
9       Z        |   \_ proctest
8       Z        |   \_ proctest
7       Z        |   \_ proctest
6       Z        |   \_ proctest
5       Z        |   \_ proctest
11      Z        |   \_ proctest
2       S        \_ sh
17      RN           \_ pstree
$ 
```

## Test 5

```
$ proctest 5 
Testing procinfo syscall
fork:  4 ->  6
fork:  4 ->  5
fork:  5 ->  7
fork:  5 ->  8
$ ps
PID     PPID    State   Name
1       -       S       init
2       1       S       sh
5       4       S       proctest
4       1       S       proctest
6       4       S       grep
7       5       S       cat
8       5       S       wc
10      2       RN      ps
$ pstree
PID     State   Name
1       S       init
4       S        \_ proctest
6       S        |   \_ grep
5       S        |   \_ proctest
8       S        |       \_ wc
7       S        |       \_ cat
2       S        \_ sh
11      RN           \_ pstree
$ 
```

## Test 6

```
$ proctest 6
Testing procinfo syscall
fork:  4 ->  5
fork:  4 ->  6
fork:  4 ->  7
fork:  4 ->  5
fork:  6 ->  9
fork:  9 -> 10
fork:  5 ->  8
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
11      5       S       proctest
4       1       RE      proctest
5       4       S       proctest
6       4       S       proctest
7       4       RE      proctest
8       5       S       proctest
9       6       RE      proctest
10      9       Z       echo
12      8       S       proctest
13      8       S       grep
14      12      S       cat
15      12      S       wc
16      11      S       proctest
17      11      S       grep
18      16      S       cat
19      16      S       wc
21      2       RN      ps
$ pstree
PID     State   Name
1       S       init
4       RE       \_ proctest
7       RE       |   \_ proctest
6       S        |   \_ proctest
9       RE       |   |   \_ proctest
10      Z        |   |       \_ echo
5       S        |   \_ proctest
8       S        |       \_ proctest
13      S        |       |   \_ grep
12      S        |       |   \_ proctest
15      S        |       |       \_ wc
14      S        |       |       \_ cat
11      S        |       \_ proctest
17      S        |           \_ grep
16      S        |           \_ proctest
19      S        |               \_ wc
18      S        |               \_ cat
2       S        \_ sh
22      RN           \_ pstree
$  
```