# Equations solver

## Introduction

This program written in C aims at solving different kinds of equations(for now, linear and quadratic equations). It is presented as a symbolic engine that parses expressions, calculate, evaluate them or determine, in the case of an equation, the best way to solve it based on its type.

The project is centered around equations, but it also provides expressions calculation and evaluations of x in a specified range and step.

```bash
usages:

- Expression calculator: ./equation-solver EXPR <"your_expression">
- Equation solving: ./equation-solver EQU <"your_equation">
- Expression evaluator: ./equation-solver EVAL <"your_expression_with_a_variable"> <range_start> <range_end> <step>
```

*Note: except for elementary operators(+, -, x, /), most mathematical symbols are not supported yet. You may check the part **Functions Table** for every function compatible with the program.*
(i.e: $$\sqrt a$$ would become sqrt(a)).

## Dependencies

Before explaining anything related to the engine, here is a brief description of some elementary modules, and moreover structures that will be used in our program.

### Data structures:

[**list.c**](https://github.com/SofiaCetin/equation-solver/blob/main/src/data_struct/list.c) - Provides doubly linked lists with dummies, which will greatly simplify dynamic operations on the token list.

[**stack.c**](https://github.com/SofiaCetin/equation-solver/blob/main/src/data_struct/stack.c) - Provides structures related to stacks, useful for the parentheses matching algorithm.

[**tree.c**](https://github.com/SofiaCetin/equation-solver/blob/main/src/data_struct/tree.c) - Provides tree building functions, for the syntax tree.

### Utils:

[**math_lib.C**](https://github.com/SofiaCetin/equation-solver/blob/main/src/utils/math_lib.c) - Provides or convert mathematical functions(basic or defined by the user) to make them compatible with the program.

[**mystr.c**](https://github.com/SofiaCetin/equation-solver/blob/main/src/utils/mystr.c) - Shares all functions related to char and strings. Needed for the most basic form where our equation will start -> as a string input.


## Main Architecture

The architecture is structured by 3 different parts, each playing an important part in recognizing an expression, and solving an equation.

[**lexer.c**](https://github.com/SofiaCetin/equation-solver/blob/main/src/lexer.c) - All functions related to pre-tokenization steps, such as creating a list based on the string, containing the most elementary mathematical tokens, such as T_NUMBER, T_ALPHA and T_OPERATOR.

We also check if all of the characters/symbols of the string are existing in the mathematical language **and** in the compatible symbols of the program(as said, not all mathematical symbols are recognized for now). For instance, the equation $"2x+;=5"$ would be rejected, because ";" is an undefined character both in mathematics and in this program.

[**parser.c**](https://github.com/SofiaCetin/equation-solver/blob/main/src/parser.c) - At first, more in-depth tokenization of the list. We provide more precise tokens such as T_FUNCTION, T_SUM, T_VARIABLE, etc. The distinction of alpha chars describing functions(based on the FUNCTION table) and variables is made. 
We're now able to fully check if the equation has a correct mathematical syntax. This is another step where the equation could possibly be rejected.
Then, if the equation has a valid syntax, we build the syntax tree associated with the expression.

[**solver.c**](https://github.com/SofiaCetin/equation-solver/blob/main/src/solver.c) - The solver role is to determine which algorithm to use to solve the equation(linear, quadratic, etc...), since each equation type has different ways of being solved. It is also simplifying the expression as much as possible to lighten the final solving step.

[**equations**](https://github.com/SofiaCetin/equation-solver/tree/main/src/equations) - This folder contains all algorithms for each type of equation(compatible with the program) to solve them. Most of the time, they are recursive algorithms based on general mathematics formulas. You can get more details down below in the **Solving Models** part.

## Parsing Model

The method of parsing used in this program is called *Recursive Descent Parsing*. We use three functions representing different levels of priority: **parse_expression**(for the beginning and parentheses), **parse_term**(for * and /) and **parse_factor**(for functions, numbers, or any other atomic element). We communicate through these functions with the help of cursors pointing towards the element we're analysing, and with recursive calls between the three functions. Thus, we are able to build a syntax tree respecting the priority in mathematics operations, and the notion of associativity.

## Solving Models

### Linear

*c.f [linear.c](https://github.com/SofiaCetin/equation-solver/blob/main/src/equations/linear.c)*

The idea behind a linear equation is that, at its most atomic form, we never have $ax * bx$. We never multiply two terms containing x together. In mathematics, a general formula including every possible linear equation is defined as:

```math
ax + b = cx + d \quad with \quad a, b, c, d\in\mathbb{R}\wedge a \neq c
```

We can use recursivity to check and solve for every term we have in our equation, left and right. Then, we substract the left side and the right side, and we end up with an equation of this form:

```math
Ax + B = 0 \quad with \quad A = a - c, B = b - d
```

And then suddenly, it becomes very easy to solve.

```math
x = \frac{-B}{A}
```

Finally, we are able to solve any type of linear equation with the help of these general formulae.

### Quadratic

*c.f [quadratic.c](https://github.com/SofiaCetin/equation-solver/blob/main/src/equations/quadratic.c)*

The quadratic algorithm is not much different from the linear one, except that we can accept $$x * x$$. Any quadratic equation can be expressed as:

```math
a_1x^2 + b_1x + c_1 = a_2x^2 + b_2x + c_2
```

We recursively extract (a, b, c) from both the left and the right side. If any of the two result is at an higher degree than 2, the equation is not quadratic and rejected. If the equation is rather quadratic, we substract the left side from the right side.

```math
Ax^2 + Bx + C = 0 \quad with \quad A = a_1 - a_2, B = b_1 - b_2, C = c_1 - c_2
```

We can now calculate the discriminant.

```math
\Delta = B^2 - 4AC
```

- If Δ > 0: two solutions, $$x = {(-B ± \sqrt\Delta)} / {(2A)}$$
- If Δ = 0: one solution, $$x = -B / (2A)$$
- If Δ < 0: no real solution

## Functions Table

You can find all recognised functions here:

- sin
- cos
- tan
- arcsin
- arccos
- arctan
- sqrt
- log
- exp
- abs
- PI

You can add your own functions, only if they require one argument of type double. Functions table and their prototype are located in the [math_lib.c](https://github.com/SofiaCetin/equation-solver/blob/main/src/utils/math_lib.c) file. Here are the steps on how you should implement them:

1 - Lengthen the functions table and add your prototype in math_lib.h

```C
#ifndef MATH_LIB_H
#define MATH_LIB_H

#define FUNCTIONS_LIST_LENGTH 13 /* <--- Here, add one to avoid out of range */

/*.........
.........
.........*/

Real cfpowl(const Real *args);
Real cfminl(const Real *args);
Real cfmaxl(const Real *args);
Real my_math_function(const Real *args); // <------ add your prototype here

extern const MathFunction FUNCTIONS[];

```

2 - Add your function code and add your function to the table in math_lib.c

```C
#include "math_lib.h"
#include <math.h>

/*.........
..........
.........*/

Real pi_func(const Real *args{
    return M_PI;
}

Real my_math_function(const Real *args{
    /*..........
    your code
    .........*/
    return value; // <--- value is of Real(double) type
}

const MathFunction FUNCTIONS[FUNCTIONS_LIST_LENGTH] = {
    {"arcsin", cfasinl, 1},
    {"sin", cfsinl, 1},
    {"arccos", cfacosl, 1},
    /*..........
    code
    ..........*/
    {"PI", pi_func, 1},
    {"myMathFunction", my_math_function, 1}
};

```

Your function may now be recognized by the program.
  
## Possible improvements

I may update and improve this solver(once I get both time and motivation together). As you can see, not everything is implemented yet because it takes a lot of time to build an engine that can recognize every mathematical symbols and solve any equation, especially in C, and I'm still learning about parsers structures because this notion is brand new for me. Note that this means the program is not yet a total guarantee on the result you may be getting with the equation you type even though your equation is correctly written and supposedly solvable by the program. The issues tab is here and even though I may be busy with uni, I can still find some free time to figure it out.

**Anyways, here are the planned improvements:**

- More solving variations(for instance, solver for trigonomial equations when x or an expression containing x is a parameter of sin, cos or tan)

- Two parameters functions compatibility(need to update the parser to read ',' in two parameters functions such as min and max)

- Systems solving with matrices and Gauss' Algorithm

## Sources and Special Thanks

- [LL(1) parsing implementation in Python, by gnebehay](https://github.com/gnebehay/parser)
- [French brief description of parsers](https://thunderbit.com/fr/blog/what-is-parser)
- [Linear equations reminder, for my solver](https://fr.wikipedia.org/wiki/%C3%89quation_lin%C3%A9aire)
- [Quadratic equations reminder, for my solver](https://en.wikipedia.org/wiki/Quadratic_formula)