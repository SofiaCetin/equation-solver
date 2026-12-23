# Equations solver

## Introduction

This program written in C aims at solving linear and quadratic equations(Future solvers for other equation types may be added). It is presented as a symbolic engine that parses and determine the best way to solve the equation based on its type. Here are the steps of the algorithm explained as briefly as possible:

### Dependencies

Before starting anything related to the engine, we need to figure out elementary functions, and moreover structures that will be used in our program. You can find right below more description about the modules.

Data structures:

**list.h**: Provides doubly linked lists with dummies, which will greatly simplify dynamic operations on the token list.

**stack.h**: Provides structures related to stacks, useful for the parentheses matching algorithm.

Utils:

**math_lib.h**: Provides or convert mathematical functions(basic or defined by the user) to make them compatible with the program.

**mystr.h**: Shares all functions related to char and strings. Needed for the most basic form where our equation will start -> as a string input.


### Main architecture

The architecture is structured by 3 different parts, each playing an important part in recognizing and solving an equation.

**Lexer** -> All functions related to pre-tokenization steps, such as creating a list based on the string, containing the most elementary mathematical tokens, such as T_NUMBER, T_ALPHA and T_OPERATOR.

We also check if all of the characters/symbols of the string are existing in the mathematical language. For instance, the equation $2x+;=5$ would be rejected, because ";" is an undefined character in mathematics.

**Parser** -> At first, more in-depth tokenization of the list. We provide more precise tokens such as T_FUNCTION, T_CONSTANT, T_VARIABLE. The distinction of alpha chars describing functions(based on the FUNCTION table), constants(based on the CONSTANTS table) and variables is made. 
We're now able to check if the equation has a correct mathematical syntax. This is another step where the equation could possibly be rejected.
Then, if the equation has a valid syntax, we build the syntax tree associated with the expression.

**Solver** -> The solver role is to determine which algorithm to use to solve the equation(linear, quadratic, etc...), since each equation type has different ways of being solved. It is also simplifying the expression as much as possible to lighten the final solving step.

### Parsing model

The method of parsing used in this program is called *Recursive Descent Parsing*. We use three functions representing different levels of priority: parse_expression(for the beginning and parentheses), parse_term(for * and /) and parse_factor(for functions, numbers, or any other atomic element). We communicate through these functions with the help of cursors pointing towards the element we're analysing, and with recursive calls between the three functions. Thus, we are able to build a syntax tree respecting the priority in mathematics operations, and the notion of associativity.

### Solving models

Linear:

The idea behind a linear equation is that, at its most atomic form, we never have $ax * bx$. We never multiply two terms containing x together. In mathematics, a general formula including every possible linear equation is defined as:

```math
ax + b = cx + d
```

with 
```math
a, b, c, d\in\mathbb{R}\wedge a \neq c
```

We can use recursivity to check and solve for every term we have in our equation. Then, we substract the left side and the right side, and we end up with an equation of this form:

```math
Ax + B = 0
```

with

```math
A = a - c, B = b - d
```

And then suddenly, it becomes very easy to solve.

```math
x = \frac{-B}{A}
```

Finally, we are able to solve any type of linear equation with the help of these general formulae.

Quadratic:


### Limits and what to improve

- For now, this program can only solve linear and quadratic equations.

- Functions are not fully operational: Since I was on a time limit for this school project, functions are for now only recognised in the parser. Equations containing recognised functions such as sin, cos and so will block at the parsing or pre simplification step. Functions compatibily will be added later. Plus, some need special solving techniques, especially trigonomial equations.

- A test file needs to be added to be able to test the program on various types of equations.
