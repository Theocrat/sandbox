# sandbox
_A safe way to dynamically allocate memory in C_

## Objectives

C is not considered a friendly language for dynamic memory allocation. While other languages have
suave ways of handling heap allocations at runtime, C does this by asking the operating system to
churn out freshly allocated memory, and then hands you a void pointer to that memory.

While it is perfectly possible to allocate memory to pointers at runtime without breaking anything,
it would take considerable focus and effort to do this safely. This has earned the C programming 
language its infamy as a 'hard' language.

The `sandbox` is a way to allocate memory dynamically while being able to clean it all up in one
swift stroke. This makes it easier to track allocations in heap, so that programmers can delegate
the memory handling to the sandbox tool and focus on implementing their algorithms.

## Usage

Some functions need to dynamically allocate to memory, and this allocation needs to be temporary.
At the end of each iteration of the mainloop, we need to remember to clean up all the allocations.
Such functions can receive an additional argument in the form of a `SandBox` object (`SandBox` is
a struct).

Those functions must allocate _only_ inside that sandbox, except when the allocation is to last 
more than one iteration of the mainloop.

At the end of the loop, we simply clean the `Sandbox` object.