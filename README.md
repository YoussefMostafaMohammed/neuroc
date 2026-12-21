# Neuroc

**Building a neural network from scratch in C.**

neuroc is a hands-on exploration of **C programming, low-level computing, numerical algorithms, and machine learning**.

The main goal is to build a neural network from scratch in C, understanding the mathematics, algorithms, and underlying computations instead of relying on high-level machine learning frameworks.

The repository follows an incremental learning path. Each topic introduces concepts, techniques, and implementations that become building blocks for the next stage. What starts with understanding C, memory, and floating-point representation gradually develops into numerical algorithms, matrix operations, and eventually a complete neural network.

I use C to implement concepts from first principles, experiment with different approaches, investigate their trade-offs, and document what I learn along the way.

The objective is not just to reproduce an implementation, but to understand **how it works, why it works, and what happens under the hood.**

## What this repository explores

- **C programming:** Modular code, memory management, compilation, linking, and project organization.
- **Build systems:** GNU Make, automatic dependency tracking, build automation, and code generation.
- **Computer representation:** Bits, data types, floating-point numbers, and IEEE 754.
- **Random number generation:** Pseudo-random number generators, uniform floating-point sampling, and Gaussian random number generation.
- **Numerical computing:** Statistical distributions, floating-point precision, numerical accuracy, and mathematical algorithms.
- **Data visualization:** Terminal histograms, matrix visualization, and heatmaps.
- **Linear algebra:** Matrix representation, matrix operations, multiplication, and memory-access optimization.
- **Software testing:** Building a lightweight testing workflow for C without depending on an external testing framework.
- **Machine learning:** Neural network architecture, forward propagation, loss functions, numerical gradients, backpropagation, and gradient descent.
- **Practical application:** Training a neural network to recognize handwritten digits using the MNIST dataset.

## Learning progression

The repository is organized as a continuous learning path. Each stage builds on concepts and implementations introduced in earlier stages.

### 1. Build systems and development foundations

Before building numerical algorithms, the first step is understanding how to organize and compile C programs.

Topics include:

- Compilation and linking.
- Makefile targets and prerequisites.
- Automatic and special Make variables.
- Pattern rules and source-file discovery.
- Separate compilation and modular code.
- Automatic header dependency tracking.
- Improving the build workflow with reusable Makefile templates.

**Current notes:**

- [`01-makefile.md`](notes/01-makefile.md)
- [`01-makefile-magic-variable.md`](notes/01-makefile-magic-variable.md)

### 2. Data visualization

Numerical algorithms become easier to understand when their output can be visualized.

The next step is building a reusable terminal plotting module and using histograms to inspect numerical distributions.

Topics include:

- Building terminal-based histograms.
- Representing numerical distributions using Unicode block characters.
- Scaling and mapping values to a visual range.
- Reusing plotting functionality across different experiments.

**Current implementation and notes:**

- [`03-histogram-plot.md`](notes/03-histogram-plot.md)

### 3. Random number generation

Random numbers are essential in numerical experiments and machine learning. They are also important when initializing neural network weights.

This stage explores how random number generators work and how to produce useful distributions.

Topics include:

- Understanding pseudo-random number generators.
- Implementing a random number generator from scratch.
- Generating uniformly distributed random values.
- Converting integer random values into floating-point values.
- Visualizing and analyzing generated distributions.
- Comparing statistical properties such as mean, variance, and kurtosis.

**Current notes:**

- [`04-rng.md`](notes/04-rng.md)
- [`05_rng2.md`](notes/05_rng2.md)

### 4. Floating-point representation

Numerical computing depends heavily on understanding how computers represent real numbers.

This stage explores the IEEE 754 floating-point format and how individual bits determine a floating-point value.

Topics include:

- Sign, exponent, and mantissa.
- IEEE 754 representation.
- Floating-point precision and limitations.
- Normalized and subnormal numbers.
- Inspecting floating-point values at the bit level.
- Understanding how floating-point representation affects numerical algorithms.

**Current notes:**

- [`04-floats.md`](notes/04-floats.md)

### 5. Better random floats and Gaussian distributions

Building on the RNG and floating-point implementations, this stage investigates how to generate better random floating-point values and efficiently sample from a normal distribution.

Topics include:

- Generating floating-point values using integer bits.
- Understanding the available precision of floating-point samples.
- Exploring Gaussian random number generation.
- Understanding the central limit theorem.
- Measuring distribution quality using mean, variance, and kurtosis.
- Implementing the Ziggurat algorithm.
- Benchmarking random number generation performance.

**Current notes:**

- [`05_rng2.md`](notes/05_rng2.md)
- [`06-fgrng.md`](notes/06-fgrng.md)

### 6. Procedural C code generation

Some algorithms require lookup tables or precomputed values. Instead of calculating everything at runtime, we can generate C source code ahead of time.

This stage explores using one C program to generate another C source file and integrating that process into the build system.

Topics include:

- Generating valid C source code programmatically.
- Precomputing lookup tables.
- Separating code generation from runtime execution.
- Integrating generated source files into GNU Make.
- Exploring performance improvements through precomputation.

### 7. Linear algebra and matrix operations

Neural networks rely heavily on matrix and vector operations. This stage introduces reusable matrix operations that will later become one of the core components of the neural network implementation.

Topics include:

- Representing matrices in C.
- Designing reusable matrix data structures.
- Matrix initialization and printing.
- Matrix multiplication from scratch.
- Understanding memory layout and access patterns.
- Improving cache efficiency and computational performance.
- Benchmarking different implementations.

### 8. Testing C programs

As the codebase grows, testing becomes increasingly important, especially when matrix operations are used by more complex algorithms.

This stage explores building a simple testing workflow without relying on an external C testing framework.

Topics include:

- Writing test functions.
- Implementing assertions.
- Organizing and executing tests.
- Testing matrix operations.
- Catching numerical and logical errors.
- Integrating testing into the Makefile workflow.

### 9. Neural networks from scratch

With the numerical, random generation, and matrix foundations in place, the focus shifts toward implementing a neural network in C.

The first implementation uses the XOR problem as a small example to understand how a neural network works.

Topics include:

- Understanding neurons and layers.
- Fully connected neural network architecture.
- Weights and biases.
- Activation functions, including Sigmoid.
- Representing network parameters using matrices.
- Forward propagation.
- Vectorization and batch processing.
- Calculating loss.
- Estimating numerical gradients.
- Gradient descent and network training.

The initial objective is to build a small network that learns the XOR operation and understand every calculation involved.

### 10. Backpropagation and optimization

Once the forward pass is understood, the next step is deriving and implementing backpropagation.

Rather than treating backpropagation as a black-box algorithm, the goal is to understand how it follows from calculus and the chain rule.

Topics include:

- Loss functions and their derivatives.
- Understanding computational dependency graphs.
- The chain rule.
- Derivatives of activation functions.
- Calculating gradients of weights and biases.
- Backpropagating gradients through multiple layers.
- Implementing backpropagation in C.
- Comparing analytical gradients with numerical estimates.
- Updating parameters using gradient descent.

### 11. Matrix visualization

Visualizing matrix values becomes particularly useful when debugging and understanding neural network internals.

This stage extends the plotting functionality to support two-dimensional matrix visualization.

Topics include:

- Representing matrix values as terminal pixels.
- Generating matrix heatmaps.
- Mapping numerical values to colors.
- Implementing HSL-to-RGB conversion.
- Visualizing weights, activations, and other numerical data.
- Using visualization to inspect neural network behavior.

### 12. Practical application: MNIST

The final objective is to train the implemented neural network on the MNIST handwritten-digit dataset.

This stage combines the components developed throughout the repository into a practical machine learning application.

Topics include:

- Downloading and processing the MNIST dataset.
- Understanding the IDX file format.
- Reading binary files and handling endianness.
- Extracting image dimensions, pixels, and labels.
- Converting images into matrix representations.
- Implementing one-hot encoding.
- Designing a network for digit classification.
- Implementing a Softmax output layer.
- Using cross-entropy loss.
- Training with batches.
- Evaluating predictions using test data.
- Visualizing handwritten digits and learned weights.
- Investigating accuracy and performance improvements.

The final goal is a working handwritten-digit classifier implemented entirely in C from scratch.

## Building and running

The repository uses GNU Make to organize the compilation process.

Build from the repository root:

```bash
make
```

The root Makefile defines the available targets and compilation rules.

Check the Makefile for additional commands and instructions.

## Tools and environment

| Tool | Purpose |
|---|---|
| C | Primary programming language |
| GCC | C compiler |
| GNU Make | Build automation |
| Git | Version control |
| Markdown | Documentation |
| Linux | Development environment |
| Bash | Shell scripting and automation |

Individual experiments may introduce additional tools when they are useful.

## Development approach

The learning process follows an incremental cycle:

**Learn → Understand → Experiment → Implement → Test → Analyze → Document**

Each topic starts with understanding the underlying concepts and mathematics. I then explore the idea through small C implementations, experiment with alternative approaches, inspect the results, debug unexpected behavior, and document what I learn.

Whenever possible, algorithms and supporting utilities are implemented from scratch instead of relying on existing abstractions.

Throughout the process, I also investigate:

- Correctness and numerical accuracy.
- Memory representation and memory access patterns.
- Algorithmic complexity.
- Computational performance.
- Testing and debugging techniques.
- Code organization and reusability.

The notes serve as a reference for the reasoning, experiments, commands, and observations accumulated throughout the project.

## Goal

The long-term goal of neuroc is to develop a deeper understanding of how numerical computing and machine learning work at a lower level by building a neural network entirely in C.

From Makefiles and floating-point representation, through random number generation and matrix operations, to forward propagation, backpropagation, and handwritten-digit recognition, every stage contributes to understanding the complete system.

**neuroc is about learning by building: understanding the mathematics, implementing the algorithms, and putting all the pieces together in C.**
