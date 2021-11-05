#include "threads/thread.h"
#include <debug.h>
#include <stddef.h>
#include <random.h>
#include <stdio.h>
#include <string.h>
#include "threads/flags.h"
#include "threads/interrupt.h"
#include "threads/intr-stubs.h"
#include "threads/palloc.h"
#include "threads/switch.h"
#include "threads/synch.h"
#include "threads/vaddr.h"
#include "threads/fixed_point.h"
<<<<<<< HEAD

=======
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
#ifdef USERPROG
#include "userprog/process.h"
#endif

<<<<<<< HEAD
=======
fixed_t load_avg;

>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
/* Random value for struct thread's `magic' member.
   Used to detect stack overflow.  See the big comment at the top
   of thread.h for details. */
#define THREAD_MAGIC 0xcd6abf4b

/* List of processes in THREAD_READY state, that is, processes
   that are ready to run but not actually running. */
static struct list ready_list;

/* List of all processes.  Processes are added to this list
   when they are first scheduled and removed when they exit. */
static struct list all_list;

/* Idle thread. */
static struct thread *idle_thread;

/* Initial thread, the thread running init.c:main(). */
static struct thread *initial_thread;

/* Lock used by allocate_tid(). */
static struct lock tid_lock;

/* Stack frame for kernel_thread(). */
<<<<<<< HEAD
struct kernel_thread_frame {
    void *eip;                  /* Return address. */
    thread_func *function;      /* Function to call. */
    void *aux;                  /* Auxiliary data for function. */
};
=======
struct kernel_thread_frame
  {
    void *eip;                  /* Return address. */
    thread_func *function;      /* Function to call. */
    void *aux;                  /* Auxiliary data for function. */
  };
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f

/* Statistics. */
static long long idle_ticks;    /* # of timer ticks spent idle. */
static long long kernel_ticks;  /* # of timer ticks in kernel threads. */
static long long user_ticks;    /* # of timer ticks in user programs. */

/* Scheduling. */
#define TIME_SLICE 4            /* # of timer ticks to give each thread. */
static unsigned thread_ticks;   /* # of timer ticks since last yield. */

/* If false (default), use round-robin scheduler.
   If true, use multi-level feedback queue scheduler.
   Controlled by kernel command-line option "-o mlfqs". */
bool thread_mlfqs;

<<<<<<< HEAD
int load_avg;//zhy

static void kernel_thread(thread_func *, void *aux);

static void idle(void *aux UNUSED);

static struct thread *running_thread(void);

static struct thread *next_thread_to_run(void);

static void init_thread(struct thread *, const char *name, int priority);

static bool is_thread(struct thread *)UNUSED;
                                      static void *alloc_frame(struct thread *, size_t size);
                                      static void schedule(void);
                                      void thread_schedule_tail(struct thread *prev);
                                      static tid_t allocate_tid(void);
=======
static void kernel_thread (thread_func *, void *aux);

static void idle (void *aux UNUSED);
static struct thread *running_thread (void);
static struct thread *next_thread_to_run (void);
static void init_thread (struct thread *, const char *name, int priority);
static bool is_thread (struct thread *) UNUSED;
static void *alloc_frame (struct thread *, size_t size);
static void schedule (void);
void thread_schedule_tail (struct thread *prev);
static tid_t allocate_tid (void);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f

/* Initializes the threading system by transforming the code
   that's currently running into a thread.  This can't work in
   general and it is possible in this case only because loader.S
   was careful to put the bottom of the stack at a page boundary.

   Also initializes the run queue and the tid lock.

   After calling this function, be sure to initialize the page
   allocator before trying to create any threads with
   thread_create().

   It is not safe to call thread_current() until this function
   finishes. */
<<<<<<< HEAD
        void
        thread_init(void)
{
    ASSERT(intr_get_level() == INTR_OFF);

    lock_init(&tid_lock);
    list_init(&ready_list);
    list_init(&all_list);

    /* Set up a thread structure for the running thread. */
    initial_thread = running_thread();
    init_thread(initial_thread, "main", PRI_DEFAULT);
    initial_thread->status = THREAD_RUNNING;
    initial_thread->tid = allocate_tid();
=======
void
thread_init (void)
{
  ASSERT (intr_get_level () == INTR_OFF);

  lock_init (&tid_lock);
  list_init (&ready_list);
  list_init (&all_list);

  /* Set up a thread structure for the running thread. */
  initial_thread = running_thread ();
  init_thread (initial_thread, "main", PRI_DEFAULT);
  initial_thread->status = THREAD_RUNNING;
  initial_thread->tid = allocate_tid ();
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Starts preemptive thread scheduling by enabling interrupts.
   Also creates the idle thread. */
void
<<<<<<< HEAD
thread_start(void) {
    /* Create the idle thread. */
    struct semaphore idle_started;
    sema_init(&idle_started, 0);
    thread_create("idle", PRI_MIN, idle, &idle_started);

    load_avg = 0;//zhy

    /* Start preemptive thread scheduling. */
    intr_enable();

    /* Wait for the idle thread to initialize idle_thread. */
    sema_down(&idle_started);
=======
thread_start (void)
{
  /* Create the idle thread. */
  struct semaphore idle_started;
  sema_init (&idle_started, 0);
  thread_create ("idle", PRI_MIN, idle, &idle_started);

  load_avg = FP_CONST (0);

  /* Start preemptive thread scheduling. */
  intr_enable ();

  /* Wait for the idle thread to initialize idle_thread. */
  sema_down (&idle_started);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Called by the timer interrupt handler at each timer tick.
   Thus, this function runs in an external interrupt context. */
void
<<<<<<< HEAD
thread_tick(void) {
    struct thread *t = thread_current();

    /* Update statistics. */
    if (t == idle_thread)
        idle_ticks++;
#ifdef USERPROG
        else if (t->pagedir != NULL)
          user_ticks++;
#endif
    else
        kernel_ticks++;

    /* Enforce preemption. */
    if (++thread_ticks >= TIME_SLICE)
        intr_yield_on_return();
=======
thread_tick (void)
{
  struct thread *t = thread_current ();

  /* Update statistics. */
  if (t == idle_thread)
    idle_ticks++;
#ifdef USERPROG
  else if (t->pagedir != NULL)
    user_ticks++;
#endif
  else
    kernel_ticks++;

  /* Enforce preemption. */
  if (++thread_ticks >= TIME_SLICE)
    intr_yield_on_return ();
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Prints thread statistics. */
void
<<<<<<< HEAD
thread_print_stats(void) {
    printf("Thread: %lld idle ticks, %lld kernel ticks, %lld user ticks\n",
           idle_ticks, kernel_ticks, user_ticks);
=======
thread_print_stats (void)
{
  printf ("Thread: %lld idle ticks, %lld kernel ticks, %lld user ticks\n",
          idle_ticks, kernel_ticks, user_ticks);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Creates a new kernel thread named NAME with the given initial
   PRIORITY, which executes FUNCTION passing AUX as the argument,
   and adds it to the ready queue.  Returns the thread identifier
   for the new thread, or TID_ERROR if creation fails.

   If thread_start() has been called, then the new thread may be
   scheduled before thread_create() returns.  It could even exit
   before thread_create() returns.  Contrariwise, the original
   thread may run for any amount of time before the new thread is
   scheduled.  Use a semaphore or some other form of
   synchronization if you need to ensure ordering.

   The code provided sets the new thread's `priority' member to
   PRIORITY, but no actual priority scheduling is implemented.
   Priority scheduling is the goal of Problem 1-3. */
tid_t
<<<<<<< HEAD
thread_create(const char *name, int priority,
              thread_func *function, void *aux) {
    struct thread *t;
    struct kernel_thread_frame *kf;
    struct switch_entry_frame *ef;
    struct switch_threads_frame *sf;
    tid_t tid;

    ASSERT(function != NULL);

    /* Allocate thread. */
    t = palloc_get_page(PAL_ZERO);
    if (t == NULL)
        return TID_ERROR;

    /* Initialize thread. */
    init_thread(t, name, priority);
    tid = t->tid = allocate_tid();

    /* Stack frame for kernel_thread(). */
    kf = alloc_frame(t, sizeof *kf);
    kf->eip = NULL;
    kf->function = function;
    kf->aux = aux;

    /* Stack frame for switch_entry(). */
    ef = alloc_frame(t, sizeof *ef);
    ef->eip = (void (*)(void)) kernel_thread;

    /* Stack frame for switch_threads(). */
    sf = alloc_frame(t, sizeof *sf);
    sf->eip = switch_entry;
    sf->ebp = 0;

    /* Add to run queue. */
    thread_unblock(t);

    /* ??maybe bug */
    thread_yield();//change by rym

    return tid;
=======
thread_create (const char *name, int priority,
               thread_func *function, void *aux)
{
  struct thread *t;
  struct kernel_thread_frame *kf;
  struct switch_entry_frame *ef;
  struct switch_threads_frame *sf;
  tid_t tid;
  enum intr_level old_level;

  ASSERT (function != NULL);

  /* Allocate thread. */
  t = palloc_get_page (PAL_ZERO);
  if (t == NULL)
    return TID_ERROR;

  /* Initialize thread. */
  init_thread (t, name, priority);
  tid = t->tid = allocate_tid ();

  /* Prepare thread for first run by initializing its stack.
     Do this atomically so intermediate values for the 'stack'
     member cannot be observed. */
  old_level = intr_disable ();

  /* Stack frame for kernel_thread(). */
  kf = alloc_frame (t, sizeof *kf);
  kf->eip = NULL;
  kf->function = function;
  kf->aux = aux;

  /* Stack frame for switch_entry(). */
  ef = alloc_frame (t, sizeof *ef);
  ef->eip = (void (*) (void)) kernel_thread;

  /* Stack frame for switch_threads(). */
  sf = alloc_frame (t, sizeof *sf);
  sf->eip = switch_entry;
  sf->ebp = 0;

  intr_set_level (old_level);
  t->ticks_blocked = 0;

  /* Add to run queue. */
  thread_unblock (t);

  thread_yield ();

  return tid;
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Puts the current thread to sleep.  It will not be scheduled
   again until awoken by thread_unblock().

   This function must be called with interrupts turned off.  It
   is usually a better idea to use one of the synchronization
   primitives in synch.h. */
void
<<<<<<< HEAD
thread_block(void) {
    ASSERT(!intr_context());
    ASSERT(intr_get_level() == INTR_OFF);

    thread_current()->status = THREAD_BLOCKED;
    schedule();
=======
thread_block (void)
{
  ASSERT (!intr_context ());
  ASSERT (intr_get_level () == INTR_OFF);

  thread_current ()->status = THREAD_BLOCKED;
  schedule ();
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Transitions a blocked thread T to the ready-to-run state.
   This is an error if T is not blocked.  (Use thread_yield() to
   make the running thread ready.)

   This function does not preempt the running thread.  This can
   be important: if the caller had disabled interrupts itself,
   it may expect that it can atomically unblock a thread and
   update other data. */
void
<<<<<<< HEAD
thread_unblock(struct thread *t) {
    enum intr_level old_level;

    ASSERT(is_thread(t));

    old_level = intr_disable();
    ASSERT(t->status == THREAD_BLOCKED);
    list_insert_ordered(&ready_list, &t->elem, (list_less_func * ) & priority_cmp, NULL);//change by rym
    t->status = THREAD_READY;
    intr_set_level(old_level);
=======
thread_unblock (struct thread *t)
{
  enum intr_level old_level;

  ASSERT (is_thread (t));

  old_level = intr_disable ();
  ASSERT (t->status == THREAD_BLOCKED);
  /* list_push_back (&ready_list, &t->elem); */
  list_insert_ordered (&ready_list, &t->elem, (list_less_func *) &thread_cmp_priority, NULL);
  t->status = THREAD_READY;
  intr_set_level (old_level);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Returns the name of the running thread. */
const char *
<<<<<<< HEAD
thread_name(void) {
    return thread_current()->name;
=======
thread_name (void)
{
  return thread_current ()->name;
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Returns the running thread.
   This is running_thread() plus a couple of sanity checks.
   See the big comment at the top of thread.h for details. */
struct thread *
<<<<<<< HEAD
thread_current(void) {
    struct thread *t = running_thread();

    /* Make sure T is really a thread.
       If either of these assertions fire, then your thread may
       have overflowed its stack.  Each thread has less than 4 kB
       of stack, so a few big automatic arrays or moderate
       recursion can cause stack overflow. */
    ASSERT(is_thread(t));
    ASSERT(t->status == THREAD_RUNNING);

    return t;
=======
thread_current (void)
{
  struct thread *t = running_thread ();

  /* Make sure T is really a thread.
     If either of these assertions fire, then your thread may
     have overflowed its stack.  Each thread has less than 4 kB
     of stack, so a few big automatic arrays or moderate
     recursion can cause stack overflow. */
  ASSERT (is_thread (t));
  ASSERT (t->status == THREAD_RUNNING);

  return t;
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Returns the running thread's tid. */
tid_t
<<<<<<< HEAD
thread_tid(void) {
    return thread_current()->tid;
=======
thread_tid (void)
{
  return thread_current ()->tid;
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Deschedules the current thread and destroys it.  Never
   returns to the caller. */
void
<<<<<<< HEAD
thread_exit(void) {
    ASSERT(!intr_context());

#ifdef USERPROG
    process_exit ();
#endif

    /* Remove thread from all threads list, set our status to dying,
       and schedule another process.  That process will destroy us
       when it calls thread_schedule_tail(). */
    intr_disable();
    list_remove(&thread_current()->allelem);
    thread_current()->status = THREAD_DYING;
    schedule();
    NOT_REACHED();
=======
thread_exit (void)
{
  ASSERT (!intr_context ());

#ifdef USERPROG
  process_exit ();
#endif

  /* Remove thread from all threads list, set our status to dying,
     and schedule another process.  That process will destroy us
     when it calls thread_schedule_tail(). */
  intr_disable ();
  list_remove (&thread_current()->allelem);
  thread_current ()->status = THREAD_DYING;
  schedule ();
  NOT_REACHED ();
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Yields the CPU.  The current thread is not put to sleep and
   may be scheduled again immediately at the scheduler's whim. */
void
<<<<<<< HEAD
thread_yield(void) {
    struct thread *cur = thread_current();
    enum intr_level old_level;

    ASSERT(!intr_context());

    old_level = intr_disable();
    if (cur != idle_thread)
        list_insert_ordered(&ready_list, &cur->elem, (list_less_func * ) & priority_cmp, NULL);//change by rym
    cur->status = THREAD_READY;
    schedule();
    intr_set_level(old_level);
=======
thread_yield (void)
{
  struct thread *cur = thread_current ();
  enum intr_level old_level;

  ASSERT (!intr_context ());

  old_level = intr_disable ();
  if (cur != idle_thread)
    /* list_push_back (&ready_list, &cur->elem); */
    list_insert_ordered (&ready_list, &cur->elem, (list_less_func *) &thread_cmp_priority, NULL);
  cur->status = THREAD_READY;
  schedule ();
  intr_set_level (old_level);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Invoke function 'func' on all threads, passing along 'aux'.
   This function must be called with interrupts off. */
void
<<<<<<< HEAD
thread_foreach(thread_action_func *func, void *aux) {
    struct list_elem *e;

    ASSERT(intr_get_level() == INTR_OFF);

    for (e = list_begin(&all_list); e != list_end(&all_list);
         e = list_next(e)) {
        struct thread *t = list_entry(e,
        struct thread, allelem);
        func(t, aux);
=======
thread_foreach (thread_action_func *func, void *aux)
{
  struct list_elem *e;

  ASSERT (intr_get_level () == INTR_OFF);

  for (e = list_begin (&all_list); e != list_end (&all_list);
       e = list_next (e))
    {
      struct thread *t = list_entry (e, struct thread, allelem);
      func (t, aux);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
    }
}

/* Sets the current thread's priority to NEW_PRIORITY. */
void
<<<<<<< HEAD
thread_set_priority(int new_priority) {
    if (thread_mlfqs) {
        return;
    }
    /* change by rym */
    /* maybe bug */
    thread_current()->original_priority = new_priority;
    if (list_empty(&thread_current()->lock_list) || thread_current()->priority < new_priority) {
        thread_current()->priority = new_priority;
        thread_yield();
    }
=======
thread_set_priority (int new_priority)
{
  if (thread_mlfqs)
    return;

  enum intr_level old_level = intr_disable ();

  struct thread *current_thread = thread_current ();
  int old_priority = current_thread->priority;
  current_thread->base_priority = new_priority;

  if (list_empty (&current_thread->locks) || new_priority > old_priority)
  {
    current_thread->priority = new_priority;
    thread_yield ();
  }

  intr_set_level (old_level);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Returns the current thread's priority. */
int
<<<<<<< HEAD
thread_get_priority(void) {
    return thread_current()->priority;
=======
thread_get_priority (void)
{
  return thread_current ()->priority;
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Sets the current thread's nice value to NICE. */
void
<<<<<<< HEAD
thread_set_nice(int nice UNUSED) {
    /* Not yet implemented. */
    thread_current()->nice = nice;
    mlfqs_priority(thread_current());
    thread_yield();
=======
thread_set_nice (int nice)
{
  thread_current ()->nice = nice;
  thread_mlfqs_update_priority (thread_current ());
  thread_yield ();
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Returns the current thread's nice value. */
int
<<<<<<< HEAD
thread_get_nice(void) {
    /* Not yet implemented. */
    return thread_current()->nice;
=======
thread_get_nice (void)
{
  return thread_current ()->nice;
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Returns 100 times the system load average. */
int
<<<<<<< HEAD
thread_get_load_avg(void) {
    /* Not yet implemented. */
    return fp_to_int_round(mult_mixed(load_avg, 100));
=======
thread_get_load_avg (void)
{
  return FP_ROUND (FP_MULT_MIX (load_avg, 100));
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Returns 100 times the current thread's recent_cpu value. */
int
<<<<<<< HEAD
thread_get_recent_cpu(void) {
    /* Not yet implemented. */
    return fp_to_int_round(mult_mixed(thread_current()->recent_cpu, 100));
}

/* cmp fuction for insert thread into list by rym */
bool
priority_cmp(struct list_elem *a, struct list_elem *b, void *AUX) {
    return list_entry(a,
    struct thread, elem)->priority - list_entry(b,
    struct thread, elem)->priority > 0;
}

//zhy

void mlfqs_priority(struct thread *t) {
    if (t == idle_thread) {
        return;
    }
    int term1 = int_to_fp(PRI_MAX);
    int term2 = div_mixed(t->recent_cpu, 4);
    int term3 = 2 * t->nice;
    term1 = sub_fp(term1, term2);
    term1 = sub_mixed(term1, term3);
    t->priority = fp_to_int(term1);
    if (t->priority < PRI_MIN) {
        t->priority = PRI_MIN;
    }
    if (t->priority > PRI_MAX) {
        t->priority = PRI_MAX;
    }
}

void mlfqs_recent_cpu(struct thread *t) {
    if (t == idle_thread) {
        return;
    }
    int term1 = mult_mixed(load_avg, 2);
    term1 = div_fp(term1, add_mixed(term1, 1));
    term1 = mult_fp(term1, t->recent_cpu);
    t->recent_cpu = add_mixed(term1, t->nice);
}

void mlfqs_load_avg(void) {
    int term2 = list_size(&ready_list);
    if (thread_current() != idle_thread) {
        term2++;
    }
    int term1 = div_mixed(int_to_fp(59), 60);
    term1 = mult_fp(term1, load_avg);
    term2 = div_mixed(int_to_fp(term2), 60);
    load_avg = add_fp(term1, term2);
    ASSERT(load_avg >= 0)
}

void mlfqs_increase(void) {
    if (thread_current() == idle_thread) {
        return;
    }
    thread_current()->recent_cpu = add_mixed(
            thread_current()->recent_cpu, 1);
}

void mlfqs_update(void) {
    struct list_elem *e;
    for (e = list_begin(&all_list); e != list_end(&all_list);
         e = list_next(e)) {
        struct thread *t = list_entry(e,
        struct thread, allelem);
        if (t != idle_thread) {
            mlfqs_recent_cpu(t);
            mlfqs_priority(t);
        }
    }
}


=======
thread_get_recent_cpu (void)
{
  return FP_ROUND (FP_MULT_MIX (thread_current ()->recent_cpu, 100));
}

>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
/* Idle thread.  Executes when no other thread is ready to run.

   The idle thread is initially put on the ready list by
   thread_start().  It will be scheduled once initially, at which
   point it initializes idle_thread, "up"s the semaphore passed
   to it to enable thread_start() to continue, and immediately
   blocks.  After that, the idle thread never appears in the
   ready list.  It is returned by next_thread_to_run() as a
   special case when the ready list is empty. */
static void
<<<<<<< HEAD
idle(void *idle_started_ UNUSED) {
    struct semaphore *idle_started = idle_started_;
    idle_thread = thread_current();
    sema_up(idle_started);

    for (;;) {
        /* Let someone else run. */
        intr_disable();
        thread_block();

        /* Re-enable interrupts and wait for the next one.

           The `sti' instruction disables interrupts until the
           completion of the next instruction, so these two
           instructions are executed atomically.  This atomicity is
           important; otherwise, an interrupt could be handled
           between re-enabling interrupts and waiting for the next
           one to occur, wasting as much as one clock tick worth of
           time.

           See [IA32-v2a] "HLT", [IA32-v2b] "STI", and [IA32-v3a]
           7.11.1 "HLT Instruction". */
        asm volatile ("sti; hlt" : : : "memory");
=======
idle (void *idle_started_ UNUSED)
{
  struct semaphore *idle_started = idle_started_;
  idle_thread = thread_current ();
  sema_up (idle_started);

  for (;;)
    {
      /* Let someone else run. */
      intr_disable ();
      thread_block ();

      /* Re-enable interrupts and wait for the next one.

         The `sti' instruction disables interrupts until the
         completion of the next instruction, so these two
         instructions are executed atomically.  This atomicity is
         important; otherwise, an interrupt could be handled
         between re-enabling interrupts and waiting for the next
         one to occur, wasting as much as one clock tick worth of
         time.

         See [IA32-v2a] "HLT", [IA32-v2b] "STI", and [IA32-v3a]
         7.11.1 "HLT Instruction". */
      asm volatile ("sti; hlt" : : : "memory");
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
    }
}

/* Function used as the basis for a kernel thread. */
static void
<<<<<<< HEAD
kernel_thread(thread_func *function, void *aux) {
    ASSERT(function != NULL);

    intr_enable();       /* The scheduler runs with interrupts off. */
    function(aux);       /* Execute the thread function. */
    thread_exit();       /* If function() returns, kill the thread. */
=======
kernel_thread (thread_func *function, void *aux)
{
  ASSERT (function != NULL);

  intr_enable ();       /* The scheduler runs with interrupts off. */
  function (aux);       /* Execute the thread function. */
  thread_exit ();       /* If function() returns, kill the thread. */
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Returns the running thread. */
struct thread *
<<<<<<< HEAD
running_thread(void) {
    uint32_t *esp;

    /* Copy the CPU's stack pointer into `esp', and then round that
       down to the start of a page.  Because `struct thread' is
       always at the beginning of a page and the stack pointer is
       somewhere in the middle, this locates the curent thread. */
    asm ("mov %%esp, %0" : "=g" (esp));
    return pg_round_down(esp);
=======
running_thread (void)
{
  uint32_t *esp;

  /* Copy the CPU's stack pointer into `esp', and then round that
     down to the start of a page.  Because `struct thread' is
     always at the beginning of a page and the stack pointer is
     somewhere in the middle, this locates the curent thread. */
  asm ("mov %%esp, %0" : "=g" (esp));
  return pg_round_down (esp);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Returns true if T appears to point to a valid thread. */
static bool
<<<<<<< HEAD
is_thread(struct thread *t) {
    return t != NULL && t->magic == THREAD_MAGIC;
=======
is_thread (struct thread *t)
{
  return t != NULL && t->magic == THREAD_MAGIC;
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Does basic initialization of T as a blocked thread named
   NAME. */
static void
<<<<<<< HEAD
init_thread(struct thread *t, const char *name, int priority) {
    enum intr_level old_level;

    ASSERT(t != NULL);
    ASSERT(PRI_MIN <= priority && priority <= PRI_MAX);
    ASSERT(name != NULL);

    memset(t, 0, sizeof *t);
    t->status = THREAD_BLOCKED;
    strlcpy(t->name, name, sizeof t->name);
    t->stack = (uint8_t *) t + PGSIZE;
    t->priority = priority;
    t->original_priority = priority;      //change by rym
    list_init(&t->lock_list);             //change by rym
    t->apply_thread = NULL;               //change by rym
    t->magic = THREAD_MAGIC;

    //zhy
    t->nice = 0;
    t->recent_cpu = 0;

    old_level = intr_disable();
    list_insert_ordered(&all_list, &t->allelem, (list_less_func * ) & priority_cmp, NULL);//change by rym
    intr_set_level(old_level);
=======
init_thread (struct thread *t, const char *name, int priority)
{
  ASSERT (t != NULL);
  ASSERT (PRI_MIN <= priority && priority <= PRI_MAX);
  ASSERT (name != NULL);

  memset (t, 0, sizeof *t);
  t->status = THREAD_BLOCKED;
  strlcpy (t->name, name, sizeof t->name);
  t->stack = (uint8_t *) t + PGSIZE;
  t->priority = priority;
  t->base_priority = priority;
  list_init (&t->locks);
  t->lock_waiting = NULL;
  t->nice = 0;
  t->recent_cpu = FP_CONST (0);
  t->magic = THREAD_MAGIC;
  /* list_push_back (&all_list, &t->allelem); */
  list_insert_ordered (&all_list, &t->allelem, (list_less_func *) &thread_cmp_priority, NULL);

>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Allocates a SIZE-byte frame at the top of thread T's stack and
   returns a pointer to the frame's base. */
static void *
<<<<<<< HEAD
alloc_frame(struct thread *t, size_t size) {
    /* Stack data is always allocated in word-size units. */
    ASSERT(is_thread(t));
    ASSERT(size % sizeof(uint32_t) == 0);

    t->stack -= size;
    return t->stack;
=======
alloc_frame (struct thread *t, size_t size)
{
  /* Stack data is always allocated in word-size units. */
  ASSERT (is_thread (t));
  ASSERT (size % sizeof (uint32_t) == 0);

  t->stack -= size;
  return t->stack;
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Chooses and returns the next thread to be scheduled.  Should
   return a thread from the run queue, unless the run queue is
   empty.  (If the running thread can continue running, then it
   will be in the run queue.)  If the run queue is empty, return
   idle_thread. */
static struct thread *
<<<<<<< HEAD
next_thread_to_run(void) {
    if (list_empty(&ready_list))
        return idle_thread;
    else
        return list_entry(list_pop_front(&ready_list),
    struct thread, elem);
=======
next_thread_to_run (void)
{
  if (list_empty (&ready_list))
    return idle_thread;
  else
    return list_entry (list_pop_front (&ready_list), struct thread, elem);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Completes a thread switch by activating the new thread's page
   tables, and, if the previous thread is dying, destroying it.

   At this function's invocation, we just switched from thread
   PREV, the new thread is already running, and interrupts are
   still disabled.  This function is normally invoked by
   thread_schedule() as its final action before returning, but
   the first time a thread is scheduled it is called by
   switch_entry() (see switch.S).

   It's not safe to call printf() until the thread switch is
   complete.  In practice that means that printf()s should be
   added at the end of the function.

   After this function and its caller returns, the thread switch
   is complete. */
void
<<<<<<< HEAD
thread_schedule_tail(struct thread *prev) {
    struct thread *cur = running_thread();

    ASSERT(intr_get_level() == INTR_OFF);

    /* Mark us as running. */
    cur->status = THREAD_RUNNING;

    /* Start new time slice. */
    thread_ticks = 0;

#ifdef USERPROG
    /* Activate the new address space. */
    process_activate ();
#endif

    /* If the thread we switched from is dying, destroy its struct
       thread.  This must happen late so that thread_exit() doesn't
       pull out the rug under itself.  (We don't free
       initial_thread because its memory was not obtained via
       palloc().) */
    if (prev != NULL && prev->status == THREAD_DYING && prev != initial_thread) {
        ASSERT(prev != cur);
        palloc_free_page(prev);
=======
thread_schedule_tail (struct thread *prev)
{
  struct thread *cur = running_thread ();

  ASSERT (intr_get_level () == INTR_OFF);

  /* Mark us as running. */
  cur->status = THREAD_RUNNING;

  /* Start new time slice. */
  thread_ticks = 0;

#ifdef USERPROG
  /* Activate the new address space. */
  process_activate ();
#endif

  /* If the thread we switched from is dying, destroy its struct
     thread.  This must happen late so that thread_exit() doesn't
     pull out the rug under itself.  (We don't free
     initial_thread because its memory was not obtained via
     palloc().) */
  if (prev != NULL && prev->status == THREAD_DYING && prev != initial_thread)
    {
      ASSERT (prev != cur);
      palloc_free_page (prev);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
    }
}

/* Schedules a new process.  At entry, interrupts must be off and
   the running process's state must have been changed from
   running to some other state.  This function finds another
   thread to run and switches to it.

   It's not safe to call printf() until thread_schedule_tail()
   has completed. */
static void
<<<<<<< HEAD
schedule(void) {
    struct thread *cur = running_thread();
    struct thread *next = next_thread_to_run();
    struct thread *prev = NULL;

    ASSERT(intr_get_level() == INTR_OFF);
    ASSERT(cur->status != THREAD_RUNNING);
    ASSERT(is_thread(next));

    if (cur != next)
        prev = switch_threads(cur, next);
    thread_schedule_tail(prev);
=======
schedule (void)
{
  struct thread *cur = running_thread ();
  struct thread *next = next_thread_to_run ();
  struct thread *prev = NULL;

  ASSERT (intr_get_level () == INTR_OFF);
  ASSERT (cur->status != THREAD_RUNNING);
  ASSERT (is_thread (next));

  if (cur != next)
    prev = switch_threads (cur, next);
  thread_schedule_tail (prev);
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Returns a tid to use for a new thread. */
static tid_t
<<<<<<< HEAD
allocate_tid(void) {
    static tid_t next_tid = 1;
    tid_t tid;

    lock_acquire(&tid_lock);
    tid = next_tid++;
    lock_release(&tid_lock);

    return tid;
=======
allocate_tid (void)
{
  static tid_t next_tid = 1;
  tid_t tid;

  lock_acquire (&tid_lock);
  tid = next_tid++;
  lock_release (&tid_lock);

  return tid;
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
}

/* Offset of `stack' member within `struct thread'.
   Used by switch.S, which can't figure it out on its own. */
<<<<<<< HEAD
uint32_t thread_stack_ofs = offsetof(
struct thread, stack);

/* Check the blocked thread */
void
blocked_thread_check (struct thread *t, void *aux UNUSED)
{
    if (t->status == THREAD_BLOCKED && t->ticks_blocked > 0)
    {
        t->ticks_blocked--;
        if (t->ticks_blocked == 0)
        {
            thread_unblock(t);
        }
    }
}
=======
uint32_t thread_stack_ofs = offsetof (struct thread, stack);

/* add by hwh*/
void
blocked_thread_check (struct thread *t, void *aux UNUSED)
{
  if (t->status == THREAD_BLOCKED && t->ticks_blocked > 0)
  {
      t->ticks_blocked--;
      if (t->ticks_blocked == 0)
      {
          thread_unblock(t);
      }
  }
}

bool
thread_cmp_priority (const struct list_elem *a, const struct list_elem *b, void *aux UNUSED)
{
  return list_entry(a, struct thread, elem)->priority > list_entry(b, struct thread, elem)->priority;
}

static struct thread *
next_thread_to_run (void)
{
  if (list_empty (&ready_list))
    return idle_thread;
  else{
    struct list_elem *max_priority = list_max (&ready_list,thread_compare_priority,NULL);
    list_remove (max_priority);
    return list_entry (max_priority,struct thread,elem);
  }
}
>>>>>>> 74a2b33aae2a0a0a1f4e370f8183fc1bf446f81f
