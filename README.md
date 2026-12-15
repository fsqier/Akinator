# AKINATOR BASED ON A BINARY TREE

### This program simulates the work of an russian akinator program

## INSTRUCTIONS

**To launch the program, you need to:**

1. Create folder for programm

2. Create your database file and compile programm

```C
PS D:\C\Akinator> g++ main.cpp -o main.exe
```

3. Run main.exe
```C
PS D:\C\Akinator> ./main.exe
```

## USAGE

**You have options of akinator mode**
```C
Hi! Choose game Mode:
Guess mode(1)   Compare mode(2)
Define mode(3)  Show tree(4)
Exit(5)
```
### Отгадывание (guessing)

> [!IMPORTANT]
> To answer in this mode you should use only 0 or 1, if there is a wrong answer there is a message and new attemp to play.

**Example of guessing**
```C
Hi! Choose game Mode:
Guess mode(1)   Compare mode(2)
Define mode(3)  Show tree(4)
Exit(5)
1
it's human? 1 - yes, 0 - no
1
it's girl? 1 - yes, 0 - no
1
It's small? 1 - yes, 0 - no
0
I know you think about Sofia Pshenichnaya! 1 - yes, 0 - no
1
fine
```
If he doesn't guess, you suggest him to add the object in question.

**Example of adding new node**
```C
1
it's human? 1 - yes, 0 - no
1
it's girl? 1 - yes, 0 - no
0
It's teacher? 1 - yes, 0 - no
1
I know you think about DED! 1 - yes, 0 - no
0
Who is it?
Tairova
what is the difference?
It's physics teacher
```
### Показать дерево (show tree)

> [!IMPORTANT]
> To show image of graphviz picture Windows will automatically find the application associated with the   .png extension and launch it.

**Example of show tree mode**
![alt text](README_IMG/image_2.png).

### Определение (definition)

> [!WARNING]
> If you enter a word with a space at the end, and it does not exist in the database, you will receive a notification stating that no such item exists.

**Example of definition**
```C
Hi! Choose game Mode:
Guess mode(1)   Compare mode(2)
Define mode(3)  Show tree(4)
Exit(5)
3
Enter name: Stepa
Stepa: 
        NOT It's has bad habits
        NOT It's teacher
        NOT it's girl
        it's human
```

**Example of wrong data in definition**
```C
Hi! Choose game Mode:
Guess mode(1)   Compare mode(2)
Define mode(3)  Show tree(4)
Exit(5)
3
Enter name: mom
Object mom not found
```

### Сравнение (comparison)

> [!WARNING]
> If you enter a word with a space at the end, and it does not exist in the database, you will receive a notification stating that no such item exists.

**Example of comparison**
```C
Hi! Choose game Mode:
Guess mode(1)   Compare mode(2)
Define mode(3)  Show tree(4)
Exit(5)
2    
Enter first name: Stepa
Enter second name: DED

Common:
        it's human
        NOT it's girl
Differences:
Stepa:
        NOT It's teacher
        NOT It's has bad habits
DED:
        It's teacher
```
### Выйти (exit)

**You will complete the program execution cycle, and the database will be saved to your original file.**

## DEBUG

You havee options:

1. WITH debug
2. WITHOUT debug

### ERROR CODES AND USAGE

You have only this errors for your programm
```C
const char* error_message[] = {
    "No errors",
    "Tree pointer is NULL",
    "Memory allocation failed",
    "Tree is already destroyed",
    "Tree is already initialized",
    "Node pointer is NULL",
    "File pointer is NULL",
    "Wrong parent pointer in right child",
    "Wrong parent pointer in left child",
    "Damaged leaf node",
    "Node value is null",
};
```
It is an array, where per index of element corresponds to the number in the enum

```C
enum tree_error_t {
    TREE_OK = 0,
    NULL_TREE_PTR = 1,
    BAD_CALLOC = 2,
    ALREADY_DESTROY = 3,
    ALREADY_INIT = 4,
    NULL_NODE = 5,
    NULL_FILE_POINT = 6,
    WRONG_RIGHT_PARENTNESS = 7,
    WRONG_LEFT_PARENTNESS = 8,
    DAMAGED_LEAF_NODE = 9,
    NULL_NODE_VALUE = 10
};
```

### EXAMPLE OF MAIN

```C
int main() {
    tree_error_t error = TREE_OK;
    tree_t tree;

    error = TREE_INIT(&tree);
    if (error != TREE_OK) {
        return 1;
    }

    error = get_tree("tree.txt", &tree);
    if (error != TREE_OK) {
        tree_destroy(&tree);
        return 1;
    }

    error = start_game(&tree);
    if (error != TREE_OK) {
        tree_destroy(&tree);
        return 1;
    }

    error = write_in_file(&tree, "tree.txt");
    if (error != TREE_OK) {
        tree_destroy(&tree);
        return 1;
    }

    tree_destroy(&tree);

    return 0;
}
```
### EXAMPLE OF TXT LOG

```C
========================================
               TREE DUMP
========================================

ERROR INFORMATION:
Error code: 10: Node value is null in tree.cpp get_tree: 87

TREE INFORMATION:
List: list_t &tree = [0064FED8] created by main in main.cpp: 10
root pointer = [00D02CE0]

========================================
```

### EXAMPLE OF HTML LOG

![alt text](README_IMG\image_1.png)
