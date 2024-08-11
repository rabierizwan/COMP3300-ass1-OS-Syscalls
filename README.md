# COMP3300/COMP6330 Coding Assignment 1



# Deadline and submission instructions

**Deadline: Thursday, 22 August 2024, 5pm Canberra time**

**Late submission penalty: 100% of total mark** 


- Fork this repository to your own namespace. 
    * **Make sure** that the 'visibility' of your fork is set to **private**.
    * **Make sure** that you select _your_ namespace. (this is only applicable to students who have greater than normal Gitlab access - others will only be able to select their own namespace.)
    * **DO NOT RENAME THE PROJECT - LEAVE THE NAME AND URL SLUG EXACTLY AS IS**
    * You may notice an additional member in your project - `comp3300-2024-s2-marker`. **Do not remove this member from your project**.

- Clone the repository to your machine. You most likely will have to use HTTPS for this as SSH is unavailable to most connections.

- Make sure to commit and push to the Gitlab regularly to save your work.
 
- Make sure your work is **committed and pushed** to this repository **before** the deadline (accounting for extensions/EAPs). 
  - As per the usual, a 100% late submission deduction applies.

- Make sure you complete the [Statement of Originaility](./statement-of-originality.md) for this assignment. An incomplete Statement of Originality may result in your submission to be considered invalid. 

- Once your work has been pushed to your Gitlab, you do not need to do anything further! We are able to fork your submissions for marking.
  - You can double check your submission status by going to your fork of the assignment and checking for your most recent commit.
  - Don't be afraid to ask questions about the process in the labs or on EdStem!



# Problem description

The objective of this assignment is for students to learn how system calls are implemented, in a simple operating system (xv6). This assignment builds on the material from Lab 02 -- it is an extension of Task 2 and Task 3 of Lab 02. Make sure you go through that lab material before attempting this assignment. It is assumed that by Week 4, you will have already implemented two basic system calls needed for this assignment (the `sys_trace` and the `sys_procinfo` from Lab 02). In this assignment, you will implement extensions of these two system calls, and write a user-level program (`pstree`) to display process information returned by `sys_procinfo`. 

You must use the [xv6 source code](./xv6/) that is provided in this repository to complete this assignment. 

**IMPORTANT NOTES:** Your implementation for this assignment must only modify a subset of the following files: 

- kernel/proc.c
- kernel/syscall.c
- kernel/sysfile.c
- kernel/sysproc.c
- user/pstree.c

If you modify any files outside this set in your final submission, you risk your submission be considered invalid, and you would get 0 mark for this assignment. (See also the "Marking guidelines" below)

There are three problems for this assignment; each is detailed below. 

## Problem 1 (Marks: 50/100)

This problem is an extension of [Task 2 from Lab 02](https://gitlab.cecs.anu.edu.au/comp3300/2024/comp3300-labs/-/tree/main/lab02?ref_type=heads#task-2-tracing-system-calls).  

You are asked to implement an extension of the `trace` syscall from Lab 02, to display arguments of the syscall, in addition to the return value. Since the data strutures of each syscall may be specific for that syscall, you will implement these modifications in each syscall you want to track the argument(s) of, rather than in the generic `syscall()` function. 

For this assignment, you are asked to modify the trace system call from Lab02 to trace the arguments for the following syscalls:
- open
- close 
- read
- write
- exec 

Use the provided [tracetest program](./xv6/user/tracetest.c) to test your implementation. 
See this [sample output](./tests.md) to see the expected output of a correct implementation.



## Problem 2 (Marks: 30/100)

This problem is an extension of [Task 3 from Lab 02](https://gitlab.cecs.anu.edu.au/comp3300/2024/comp3300-labs/-/tree/main/lab02?ref_type=heads#task-3-querying-process-information).

This builds on the `procinfo` syscall. For this assignment, you are asked to query the parent ID of a process and the process state, in addition to the process ID and its name. Specifically, the data structure that holds the process information (`procinfo_t`) should now be defined as follows:

```C
struct procinfo_t {
    int pid; 
    char name[16];
    char st[3];     // process state, as a string.
                    // "UN" (UNUSED), "EM" (EMBRYO), "S" (SLEEPING)
                    // "RE" (RUNNABLE), "RN" (RUNNING), "Z" (ZOMBIE)
    struct procinfo_t * parent; 
}; 
```

This data structure is included in the header file [procinfo.h](./xv6/include/procinfo.h), which you must use to implement your `sys_procinfo` syscall. 

As with Lab 02, you are provided with a [`ps` program](./xv6/user/ps.c) to make sure that your implementation of `sys_procinfo` complies with the required interface for the user-level program. Note in particular that the state of the process is coded as a string -- see `procinfo.h` for the strings corresponding to the process state. 

A test program ([proctest.c](./xv6/user/proctest.c)) is provided for you to test your implementation of `sys_procinfo()`. When run, the program `proctest` creates a number of processes, organised in a hierarchy. You can then use the `ps` program to display the process table information.  
See this [sample output](./tests.md) to see the expected output of a correct implementation of `sys_procinfo()`.


## Problem 3 (Marks: 20/100)

For this problem, you are asked to implement a variant of `ps` program, which shall be called `pstree.c`. This program should display the process table in a "forest" form, using line indentations to indicate parent-child relationship between processes. (This corresponds to a simplified version of the linux command `ps --forest`). 
The [sample output file](./tests.md) will show you the expected output of the `pstree` command.  
Note: it is not necessary to produce the exact output as in the sample output (in particular the ASCII symbols for branches connecting a parent and a child), as long as the tree-structure of the processes is visually apparent. 


# Marking guidelines

- In the marking process, we will copy only the following files to our internal xv6 repository for testing:
    - kernel/proc.
    - kernel/syscall.c
    - kernel/sysfile.c
    - kernel/sysproc.c
    - user/pstree.c

    If the resulting repository compiles, we will proceed to the next stage. If not, you will get 0 mark, so **make sure that your implementation changes only a subset of the above files**, otherwise you risk your assignment to be considered invalid.

- Assuming your code compiles (subject to the restriction in the previous point),  marking for this assignment is entirely based on a set of (semi-)automated tests. There will be similar to [the given sample tests](tests.md) test cases will be similar to those, but with some details (such as the processes tested, the arguments to a call, etc) to ensure students do not hard-code the output of their solutions to pass these sample tests only. 


# Statement of originality

You must complete the [statement of originality form](./statement-of-originality.md) -- a missing or incomplete statement may render your submission invalid. 

The use of Generative AI Tools (e.g., ChatGPT) is permitted in this course, given that proper citation and prompts are provided, along with a description of how the tool contributed to this assignment, in the statement of originality.  

Guidelines regarding appropriate citation and use can be found on the ANU library website https://libguides.anu.edu.au/generative-ai
Marks will reflect the contribution of the student rather than the contribution of the tools. Further guidance on appropriate use should be directed to the convener for this course.


