## KERNEL FUNCTIONS AND SYSCALLS

Process & Thread Control

• fork / vfork / clone / clone3: Create a new process or thread.
• execve: Replace the current process image with a new program.
• exit / exit_group: Terminate a process or all threads in a process.
• wait4 / waitpid / waitid: Wait for child process state changes.
• getpid / getppid / gettid: Retrieve process, parent process, or thread IDs.
• sched_yield / sched_setscheduler / sched_getscheduler: Control CPU scheduling.

Signals & Synchronization

• rt_sigaction / rt_sigprocmask / rt_sigreturn: Configure and manage signal handlers and masks.
• kill / tgkill: Send signals to processes or threads.
• futex: Fast user-space locking and thread synchronization.

File & Descriptor I/O

• open / openat / openat2: Open or create a file and return a file descriptor.
• read / write / pread64 / pwrite64: Read from or write to a file descriptor.
• close / close_range: Close open file descriptors.
• lseek: Reposition the file read/write offset.
• dup / dup2 / dup3 / fcntl: Duplicate or manipulate file descriptors.
• stat / fstat / lstat / statx: Query file metadata and status.
• pipe / pipe2: Create a unidirectional data channel.
• ioctl: Perform device-specific input/output operations.

Filesystem & Directory Management

• mkdir / rmdir / unlink / unlinkat: Create or remove directories and file links.
• rename / renameat2: Rename or move a file or directory.
• chdir / fchdir / getcwd: Change or get the current working directory.
• chmod / chown / fchown: Change file permissions or ownership.
• mount / umount2: Mount or unmount filesystems.
• fsync / fdatasync / sync: Flush modified file data and metadata to storage.

Memory Management

• mmap / munmap: Map or unmap files or memory into the address space.
• mprotect: Set memory access permissions (read, write, execute).
• brk / mremap: Adjust or resize data segment / mapped memory regions.
• mlock / munlock / madvise: Lock pages in RAM or advise the kernel on memory usage.

Networking & Inter-Process Communication (IPC)

• socket / socketpair: Create a network or local communication endpoint.
• bind / listen / accept / accept4 / connect: Set up server or client socket connections.
• sendto / recvfrom / sendmsg / recvmsg: Send and receive messages over sockets.
• setsockopt / getsockopt / shutdown: Configure or close socket connections.
• shmget / shmat / shmdt / semget / semop / msgget / msgsnd / msgrcv: System V shared memory, semaphores, and message queues.

I/O Multiplexing & Asynchronous I/O

• poll / ppoll / select / pselect6: Wait for events on multiple file descriptors.
• epoll_create1 / epoll_ctl / epoll_wait: Scalable event notification for large numbers of descriptors.
• io_uring_setup / io_uring_enter / io_uring_register: Asynchronous ring-buffer I/O interface.

Time, Security, & System Info

• clock_gettime / clock_settime / clock_nanosleep: Read clocks, set time, or sleep with precision.
• getuid / setuid / getgid / setgid: Query or change user and group IDs.
• uname / sysinfo / getrandom: Query system/kernel info or retrieve cryptographic entropy.
• seccomp / prctl / capset: Restrict syscalls, set process attributes, or manage capabilities.
