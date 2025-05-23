#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>
//#include <assert.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pthread.h>

// Macro definitions
#define ARR_SIZE 11
#define ARR_INIT "aaaaaaaaaa"
#define log(X) _Generic((X), \
    int: printf("%d\n", X), \
    char *: printf("%s\n", X), \
    default: fprintf(stderr, "Not supported type\n"));

// Function prototypes
void run_pointer_test(void);
bool run_struct_test(void);
void run_func_test(void);
void run_io_test(void);
void run_mt_test(void);

/*
 * Program entry point.
 */
int main(void) {
    //puts("Hello world!");
    printf("%s\n", "Hello world!");

    log(10);
    log("foo bar baz");
    log(2.0);
    log(__DATE__);

    run_pointer_test();

    bool failed = run_struct_test();
    if (failed) printf("Sig memory allocation error\n");

    run_func_test();

    //run_io_test();

    run_mt_test();

    return EXIT_SUCCESS;
}

void run_pointer_test(void) {
    int i = 17;
    int *ip = &i;     // Single pointer: holds the address of i
    int **ipp = &ip;  // Double pointer: holds the address of ip

    printf("Value of i:          %d\n", i);
    printf("Address of i (&i):   %p\n", (void *)&i);
    printf("Size of i in bytes:  %ld\n", sizeof(i));
    printf("Size of i in bits:   %ld\n", CHAR_BIT * sizeof(i));

    printf("Value of ip:         %p (same as &i)\n", (void *)ip);
    printf("Dereferenced *ip:    %d (same as i)\n", *ip);
    printf("Address of ip (&ip): %p\n", (void *)&ip);

    printf("Value of ipp:        %p (same as &ip)\n", (void *)ipp);
    printf("Dereferenced *ipp:   %p (same as ip / &i)\n", (void *)*ipp);
    printf("Double deref **ipp:  %d (same as i)\n", **ipp);

    // Strings are arrays, which are pointers
    char str[ARR_SIZE] = ARR_INIT;
    // Static assertions are checked at compile time (C11+)
    /*static_assert(
        sizeof(str) > 10,
        "str size must be larger than 10"
    );*/

    printf("%s\n", str);
    printf("String encoding: %s\n", getenv("LANG"));
    printf("Backing array size: %ld\n", sizeof(str));
    printf("String length: %ld\n", strlen(str));
    for (unsigned int i = 0; i < 10; i++) {
        str[i] = 'a' + i; // 'a' == 97 (ASCII code point)
                          // Array decay to first element pointer.
                          // 'str[i]' is equivalent to '*(str + i)'
                          // where we use the dereference operator
                          // to get the value.
    }
    str[10] = '\0'; // null char
    printf("%s\n", str);
}

bool run_struct_test(void) {
    // Sig as a type alias for a pointer to struct sig_type
    typedef struct sig_type *Sig;
    struct sig_type {
        int num;
        char name[20];
        char desc[100];
    };

    void print_sig(Sig x) {
        printf("Signal: \n"
               "  - name: %s\n"
               "  - desc: %s\n",
               x->name, x->desc);
    }

    Sig s1 = (struct sig_type *)malloc(sizeof(struct sig_type));
    if (s1 == NULL) return EXIT_FAILURE;

    s1->num = 5;
    strcpy(s1->name, "SIGINT");
    strcpy(s1->desc, "Interrupt from keyboard");
    print_sig(s1);

    free(s1);   // Release memory
    s1 = NULL;  // Set NULL to avoid dangling pointers

    // Flexible array member (size is not known before runtime)
    typedef struct {
        size_t num;
        int data[];
    } widget;

    void *func(size_t array_size) {
        widget *p = (widget *)malloc(sizeof(widget) + sizeof(int) * array_size);
        if (p == NULL) return NULL;
        p->num = array_size;
        for (size_t i = 0; i < p->num; ++i) {
            p->data[i] = 11;
        }
        return p;
    }

    widget *w = func(5);
    if (w == NULL) return EXIT_FAILURE;
    for (size_t i = 0; i < w->num; ++i) {
        printf("%d ", w->data[i]);
    }
    printf("\n");
    free(w);
    w = NULL;

    return EXIT_SUCCESS;
}

void run_func_test(void) {
    // Passing one function to another function
    int f(void) {
        printf("hello\n");
        return 0;
    }
    void g(int func(void)) {
        if (func() != 0) {
            printf("g failed\n");
        }
    }
    g(f); // Function decay to pointer
          // This is equivalent to 'g(&f);'
          // For the same reason, the g param type
          // can be rewritten to 'int (*func)(void)'

    // Invoking function from array

    // Type alias for an array of 3 pointers to functions
    // that take no arguments and return an int. Wraps the
    // embedded syntax into a clean, single-word type name.
    typedef int (*FuncArr[3])(void);

    int foo(void) { printf("%s\n", "foo"); return 0; }
    int bar(void) { printf("%s\n", "bar"); return 0; }
    int baz(void) { printf("%s\n", "baz"); return 0; }
    FuncArr funcs = { foo, bar, baz };
    funcs[1]();
}

void run_io_test(void) {
    // Using POSIX low-level system calls
    char buffer[128];
    const char *prompt = "Type something: ";

    // Write prompt to standard output (fd 1)
    if (write(STDOUT_FILENO, prompt, 16) == -1) {
        fprintf(stderr, "Can't write to standard out\n");
        exit(1);
    }

    // Read up to 127 bytes from standard input (fd 0)
    // Leave 1 byte at the end to manually add a null-terminator ('\0')
    ssize_t bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer) - 1);
    if (bytes_read == -1) {
        perror("Read failed");
    }
    buffer[bytes_read] = '\0';

    // Now write to a file
    int fd;
    mode_t mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;
    const char *pathname = "/tmp/file";

    if ((fd = open(pathname, O_WRONLY | O_CREAT | O_TRUNC, mode)) == -1) {
        fprintf(stderr, "Can’t open %s\n", pathname);
        exit(1);
    }

    if (write(fd, buffer, strlen(buffer)) == -1) {
        fprintf(stderr, "Can't write to %s\n", pathname);
        close(fd);
        exit(1);
    }

    if (fsync(fd) == -1) {
        perror("fsync");
        close(fd);
        exit(1);
    }

    printf("File written to %s\n", pathname);

    if (close(fd) == -1) {
        perror("close");
    }
}

void run_mt_test(void) {
    // Using POSIX threads
    void* worker(void* arg) {
        int id = *(int*)arg;
        printf("Hello from thread %d\n", id);
        return NULL;
    }

    pthread_t t1, t2;
    int id1 = 1, id2 = 2;

    // Create two threads running concurrently
    pthread_create(&t1, NULL, worker, &id1);
    pthread_create(&t2, NULL, worker, &id2);

    // Wait for both threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
}
