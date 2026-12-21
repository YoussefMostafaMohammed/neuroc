
In **GNU Make**, `MAKEFILE` is a special variable, but I think you mean **Makefile special variables (automatic variables)**.

These are predefined variables that GNU Make automatically assigns while executing a rule. They help you avoid hardcoding filenames and paths.

Let's understand them step by step.

## **1. Automatic variables**

Consider this Makefile:

```
main.o: main.c
	gcc -c main.c -o main.o
```

Instead of writing the filenames manually, you can use automatic variables:

```
main.o: main.c
	gcc -c $< -o $@
```

Here:

|Variable|Meaning|Value in this rule|
|---|---|---|
|`$@`|Target filename|`main.o`|
|`$<`|First prerequisite|`main.c`|
|`$^`|All prerequisites|`main.c`|

**Important:** These variables are evaluated when Make executes the recipe of a rule.

## **2. Important automatic variables**

Let's use this example:

```
app: main.o uart.o gpio.o
	gcc -o $@ $^
```

Assume the rule is being executed.

### `$@` **— Target**

Represents the target of the current rule.

```
app: main.o
	gcc -o $@ main.o
```

Equivalent to:

```
gcc -o app main.o
```

### `$<` **— First prerequisite**

Represents the first dependency listed in the rule.

```
app: main.o uart.o gpio.o
	gcc -c $<
```

Equivalent to:

```
gcc -c main.o
```

### `$^` **— All prerequisites**

Represents all dependencies, without duplicates.

```
app: main.o uart.o gpio.o
	gcc -o $@ $^
```

Equivalent to:

```
gcc -o app main.o uart.o gpio.o
```

### `$?` **— Newer prerequisites**

Represents prerequisites that are newer than the target.

For example:

```
app: main.o uart.o gpio.o
	gcc -o $@ $?
```

If only `uart.o` has been modified since `app` was built, `$?` expands to:

```
uart.o
```

### `$*` **— Stem**

Represents the stem matched by an implicit or static pattern rule.

For example:

```
%.o: %.c
	gcc -c $< -o $@
```

If Make executes this rule for `uart.o`, then:

- `$*` = `uart`
    
- `$@` = `uart.o`
    
- `$<` = `uart.c`
    

## **3. Other useful automatic variables**

| Variable | Meaning                                 |
| -------- | --------------------------------------- |
| `$@`     | Target filename                         |
| `$<`     | First prerequisite                      |
| `$^`     | All prerequisites, without duplicates   |
| `$+`     | All prerequisites, including duplicates |
| `$?`     | Prerequisites newer than target         |
| `$*`     | Stem matched by a pattern rule          |
| `$(@D)`  | Directory part of target                |
| `$(@F)`  | Filename part of target                 |
| `$(<D)`  | Directory part of first prerequisite    |
| `$(<F)`  | Filename part of first prerequisite     |

## **4. Practical embedded C example**

Imagine you have this project:

```
Project/
├── Makefile
├── main.c
├── uart.c
└── gpio.c
```

You want to compile every `.c` file into an `.o` file.

```
CC = gcc
CFLAGS = -Wall -Wextra

SRC = main.c uart.c gpio.c
OBJ = main.o uart.o gpio.o

app: $(OBJ)
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
```

Let's examine this rule:

```
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
```

When compiling `uart.c`:

| Variable | Expansion |
| -------- | --------- |
| `$@`     | `uart.o`  |
| `$<`     | `uart.c`  |
| `$*`     | `uart`    |

So Make executes:

```
gcc -Wall -Wextra -c uart.c -o uart.o
```

This is particularly useful when working with embedded projects containing dozens of source files.

**One important distinction:** Automatic variables such as `$@`, `$<`, and `$^` are only available in the context of a rule's recipe. You generally cannot use them as ordinary global variables at the top of your Makefile.