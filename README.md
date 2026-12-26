*This project has been created as part of the 42 curriculum by gdosch.*

# Philosophers 🍝

![Score: 125/100](https://img.shields.io/badge/Score-125%2F100-00b4ab?style=for-the-badge&logo=42&logoColor=white)

> "I never thought philosophy would be so deadly."

## Description

This project is an algorithmic exercise that introduces the basics of concurrent programming, specifically multithreading and multiprocessing. The goal is to solve the classic **Dining Philosophers problem**, learning how to synchronize state and prevent fatal issues like deadlocks and data races.

The repository contains two distinct implementations:
- **Mandatory (`philo`)**: Uses **multithreading** (one thread per philosopher) and **mutexes** to protect the state of the forks (one fork between each pair of philosophers).
- **Bonus (`philo_bonus`)**: Uses **multiprocessing** (one process per philosopher) and POSIX **semaphores** to represent the pool of available forks placed in the middle of the table.

### Overview
In this simulation, a number of philosophers sit at a round table with a large bowl of spaghetti in the middle. The philosophers take turns to **eat, think, or sleep**.
While they are eating, they are not thinking nor sleeping; while thinking, they are not eating nor sleeping; and, of course, while sleeping, they are not eating nor thinking.

Because eating spaghetti with only one fork is impractical, a philosopher must take two forks to eat. When a philosopher has finished eating, they put their forks back on the table and start sleeping. Once awake, they start thinking again. The simulation stops when a philosopher dies of starvation. Every philosopher needs to eat and should never starve. Philosophers don't speak with each other and don't know if another philosopher is about to die.

## Instructions

### 1. Compilation
Clone the repository and compile the desired version (`philo` or `philo_bonus`):

```bash
# For the mandatory part (threads & mutexes)
cd philo
make

# For the bonus part (processes & semaphores)
cd philo_bonus
make
```
Other available Makefile rules: `clean`, `fclean`, `re`.

### 2. Execution
Both programs take the exact same arguments:
```bash
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [number_of_times_each_philosopher_must_eat]
```
*(or `./philo_bonus`)*

* `number_of_philosophers`: The number of philosophers and forks.
* `time_to_die` (in ms): If a philosopher didn't start eating `time_to_die` ms since the beginning of their last meal or the beginning of the simulation, they die.
* `time_to_eat` (in ms): The time it takes for a philosopher to eat. During that time, they will hold two forks.
* `time_to_sleep` (in ms): The time a philosopher will spend sleeping.
* `number_of_times_each_philosopher_must_eat` (optional argument): If all philosophers have eaten at least this many times, the simulation stops. If not specified, the simulation stops when a philosopher dies.

**Examples:**
```bash
# 5 philosophers, they die if they don't eat within 800ms, it takes 200ms to eat and 200ms to sleep.
./philo 5 800 200 200

# Simulator stops if all 5 philosophers eat at least 7 times.
./philo_bonus 5 800 200 200 7
```

## After evaluation

The graded version is tagged [`v1.0-graded`](https://github.com/sys-harmony/42_Philosophers/tree/v1.0-graded). Afterwards, I ran my own tester, [codexion-fairy](https://github.com/sys-harmony/codexion-fairy), on it. Its ladder of harder and harder tables found what the evaluation had not: in a terminal, the bonus did not survive `./philo_bonus 200 410 200 200 3`, that is 200 philosophers with a 10 ms margin.

**What was wrong.** Over 15 runs in a terminal, a philosopher died in 12:

- **A race in the monitor**, in 2 of them. The monitor read the time of the last meal, then compared it with the clock. In between, the philosopher could start eating: the log showed `418 31 is eating`, then `420 31 died`.
- **Forks scattered among too many diners**, in the other 10. A semaphore let up to n − 1 philosophers reach for the forks: many held one fork and waited for a second, and the hungriest could not eat in time.

Three smaller issues came up on the way:

- Through a pipe (`| cat`, `> file`), most of the log was lost: `printf` keeps its output in a buffer, which a process killed with `SIGKILL` never writes (6 lines out of 17 got through).
- A program killed before its cleanup left its named semaphores in `/dev/shm`.
- `ft_atol_s` took an empty argument for 0, and wrapped 2⁶⁴ + 10 around to 10.

**What changed**, one commit each:

- The monitor holds the philosopher's lock from the check to the death line.
- At most n / 2 philosophers reach for the forks, so each one who does gets both.
- Each change of state is printed with a single `write`, both lines at once when a meal starts.
- Each semaphore is unlinked as soon as it is open: the forked processes keep it, and nothing is left in `/dev/shm`.
- `ft_atol_s` requires a digit and refuses anything past `INT_MAX`, in both parts.

A common start for all processes, once they are forked, was tried too: it made things worse (a death in 15 runs out of 15), so it was left out.

**Result.** The same 15 runs in a terminal: no death, against 12 before. codexion-fairy now passes all of its 142 tests and 6 Valgrind runs, on both parts, and no longer warns about the pipe, `/dev/shm`, or empty and oversized arguments.

### Second round: the mandatory part

That version passed, so I made the tester stricter. codexion-fairy then found five more errors in it, still after the evaluation, and all of them in the mandatory part:

- **A table that starves**: with `./philo 3 650 200 60 5`, someone always died, despite a margin of 50 ms. Philosophers thought for a third of their spare time: with a short sleep, they were back at the forks before their neighbours had eaten. They now think for half of it.
- **Margin lost at every round**: at an even table, that same time to think is useless once the sleep is as long as the meal. It cost 3 ms of the 10 ms of margin of `4 410 200 200`. It is gone.
- **The race in the monitor**, as in the bonus: a philosopher could start eating between the check and the death line. It hardly ever shows on its own, so the tester slows down one thread at a time. The lock is now held from the check to the death line.
- **A slow end**: each philosopher slept in one go, without seeing that it was over. `./philo 2 300 100 4000` went on for 3.9 s after the death. They now sleep in slices of 10 ms at most.
- **An exit status of 0** for zero philosophers or zero meals, in spite of the error message. It is now 3.

The lost margin and the exit status were wrong in the bonus too, and are fixed there as well.

**Result.** With 200 philosophers and a 10 ms margin, the log going through a pipe, someone died in 16 runs out of 56 before, and in none after. The stricter codexion-fairy passes without a warning on both parts: 162 tests and 6 Valgrind runs. One limit remains: in a terminal, `./philo 200 410 200 200 3` still ends in a death on my machine (WSL 2). There, each line is written while the other threads wait for the print lock, which uses up the 10 ms.

## Resources

* [POSIX Threads Programming (pthreads)](https://computing.llnl.gov/tutorials/pthreads/)
* [Dining Philosophers Problem (Wikipedia)](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
* [Mutexes and threads explained](https://www.geeksforgeeks.org/mutex-lock-for-linux-thread-synchronization/)
* [Semaphores in C](https://www.geeksforgeeks.org/use-posix-semaphores-c/)

### AI Usage
AI tools were used for generating ideas for documentation layout, reviewing the commit strategy, and finding initial references on thread synchronization. Specifically:
- Formatting the README and structuring the documentation to comply with subject requirements.
- Reviewing performance updates and writing concise, normalized git commit messages.
- Providing brief explanations of standard functions such as `gettimeofday`, `pthread_mutex_init`, and `sem_open`.
- After the evaluation, in the bonus and in `ft_atol_s`: analysing the failures found by codexion-fairy, measuring them over repeated runs, and drafting the *After evaluation* section above.
