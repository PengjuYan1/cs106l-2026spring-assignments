<p align="center">
  <img src="docs/art.png" />
</p>

# Assignment 7: Unique Pointer

Due Sunday, May 31st at 11:59PM

## Completion Notes

Completed on 2026-07-15.

本次作业实现了一个简化版 `cs106l::unique_ptr`，重点包括 RAII、禁止拷贝、支持移动语义、`operator*`、`operator->` 和 `operator bool`。在 `create_list` 中使用 `std::move` 将链表节点所有权逐步转移，避免复制 `unique_ptr`。

实现过程中遇到的几个关键问题：

- 构造函数中不能保留 `throw std::runtime_error("Not implemented...")`，否则对象会构造失败。
- `operator->()` 应该返回 `_ptr`，不是 `&_ptr`；后者是 `T**`。
- 析构函数应使用 `delete _ptr`，不是 `delete[] _ptr`，因为本作业只管理单个对象。
- `unique_ptr` 的 copy constructor 和 copy assignment 必须 `= delete`，否则会出现多个指针拥有同一块内存的问题。
- move assignment 前需要先 `delete _ptr`，释放当前对象原本拥有的资源，避免内存泄漏。
- `create_list` 中 `node->next = std::move(head)` 和 `head = std::move(node)` 是所有权转移，不是复制。

## Overview

In this assignment, you will implement a custom version of `unique_ptr` in order to gain some exposure to concepts like RAII and smart pointers that were introduced in lecture this week. In addition, you will exercise some of the skills we've seen throughout the course: templates, operator overloading, and move semantics.

There are three files you'll work with for this assignment:

- `unique_ptr.h` - Contains all the code for your `unique_ptr` implementation.
- `main.cpp` - Contains some code that uses your `unique_ptr`. You'll write one function here!
- `short_answer.txt` - Contains a few short answer questions you'll answer as you work on the assignment.

在本次作业中，你将实现一个自定义的unique_ptr版本，以接触本周讲座中介绍的RAII和智能指针等概念。此外，你还将运用课程中学习的一些技能：模板、运算符重载和移动语义。
本作业涉及三个文件：
unique_ptr.h - 包含你unique_ptr实现的所有代码。
main.cpp - 包含使用你的unique_ptr的一些代码。你将在这里编写一个函数！
short_answer.txt - 包含一些简答题，你需要在完成作业的过程中回答这些问题。

## Running your code

To run your code, first you'll need to compile it. Open up a terminal (if you are using VSCode, hit <kbd>Ctrl+\`</kbd> or go to **Terminal > New Terminal** at the top). Then make sure that you are in the `assign7/` directory and run:

```sh
g++ -std=c++20 main.cpp -o main
```

Assuming that your code compiles without any compiler errors, you can now do:

```sh
./main
```

which will actually run the `main` function in `main.cpp`.

As you are following the instructions below, we recommend intermittently compiling/testing with the autograder as a way to make sure you're on the right track!

> [!NOTE]
>
> ### Note for Windows
>
> On Windows, you may need to compile your code using
>
> ```sh
> g++ -static-libstdc++ -std=c++20 main.cpp -o main
> ```
>
> in order to see output. Also, the output executable may be called `main.exe`, in which case you'll run your code with:
>
> ```sh
> ./main.exe
> ```

## Part 1: Implementing `unique_ptr`

In the first part of the assignment, you will implement one of the smart pointers we discussed in Thursday's lecture: `unique_ptr`. The `unique_ptr` you will implement is a simpler version of the standard library's [`std::unique_ptr`](https://en.cppreference.com/w/cpp/memory/unique_ptr). Recall that a `unique_ptr` represents a pointer to dynamically allocated memory that is owned by a single (*unique*) variable. When that variable goes out of scope, it automatically cleans up the allocated memory that it owns by calling `delete`. This behaviour is known as RAII (resource acquisition is initialization). **For our purposes, you may assume that `unique_ptr` points to a single element of type T. You will not have to call `delete[]` at any point or handle pointers to dynamically allocated arrays.**

在作业的第一部分，你将实现我们在周四讲座中讨论的智能指针之一：unique_ptr。你将实现的unique_ptr是标准库中std::unique_ptr的简化版本。回想一下，unique_ptr表示指向动态分配内存的指针，该内存由单个（唯一）变量拥有。当该变量超出作用域时，它会通过调用delete自动清理其拥有的已分配内存。这种行为被称为RAII（资源获取即初始化）。就我们的目的而言，你可以假设unique_ptr指向单个类型为T的元素。你不需要在任何地方调用delete[]，也不需要处理指向动态分配数组的指针。

> [!IMPORTANT]  
> ##### `short_answer.txt`  
> **Q1:** List one or two benefits of using RAII to manage memory instead manually calling `new` and `delete`.

> [!NOTE]
> While our `unique_ptr` will not support pointers to arrays, we could add this behaviour if we wanted to. For example, the C++ standard library `std::unique_ptr` uses a *template specialization* to implement different behaviour for array pointers. Such a template specialization might look like this:
>
> 虽然我们的unique_ptr不支持指向数组的指针，但如果我们想要，可以添加这种功能。例如，C++标准库中的std::unique_ptr使用模板特化来为数组指针实现不同的行为。这样的模板特化可能看起来像这样：
>
> ```cpp
> template <typename T>
> class unique_ptr<T[]>;
> ```
>
> In effect, we would have two versions of `unique_ptr`: one for single elements and one for arrays of elements. Each version supports different operations; for example, the array version provides a subscript operator (`operator[]`) to deference elements in the array, while the single element version does not.
>
> 实际上，我们将有两种 unique_ptr 版本：一种用于单个元素，另一种用于元素数组。每个版本支持不同的操作；例如，数组版本提供下标运算符（operator[]）以访问数组中的元素，而单个元素版本则不提供。

### Implementing `unique_ptr` functionality

Take a moment to scan over the provided code for `unique_ptr` in `unique_ptr.h`. We have provided the basic interface for a `unique_ptr`: you will implement this interface. Remember, a `unique_ptr` should look and behave like a regular pointer, supporting operations like dereferencing (`operator*`) and member access (`operator->`). Several of these methods have both `const` and non-`const` versions in order for our class to be fully const-correct.

You will implement the basic pointer interface for a `unique_ptr` by implementing the following points. Each of these tasks should be relatively straightforward and can be completed by adding/changing 1-2 lines in `unique_ptr.h`:

花一点时间扫描提供的unique_ptr.h中的unique_ptr代码。我们已为unique_ptr提供了基本接口：你将实现这个接口。记住，unique_ptr应该看起来并表现得像一个普通指针，支持诸如解引用（operator*）和成员访问（operator->）等操作。为了使我们的类完全符合const正确性，其中一些方法既有const版本也有非const版本。
你将通过实现以下几点来为unique_ptr实现基本指针接口。每个任务都相对简单，可以通过在unique_ptr.h中添加或修改1-2行代码来完成。

* The `private` section of `unique_ptr`
* `unique_ptr(T* ptr)` (constructor)
* `unique_ptr(std::nullptr_t)` (constructor for `nullptr`)
* `T& operator*()`
* `const T& operator*() const`
* `T* operator->()`
* `const T* operator->() const`
* `operator bool() const`

### Implementing RAII

At this point, our `unique_ptr` will behave as if it were a raw pointer, but it will not actually do any automatic memory management such as deallocating memory when a `unique_ptr` variable goes out of scope. Add to that, our pointer is not *unique*: multiple copies of it (all pointing to the same memory) can be made indiscriminantly. For example, let's assume that our `unique_ptr` properly cleans up its data when it goes out of scope. Consider the following code block:

我们的unique_ptr的行为将如同原始指针一般，但它实际上不会执行任何自动内存管理操作，例如当unique_ptr变量超出作用域时释放内存。此外，我们的指针并非唯一：可以随意创建它的多个副本（所有副本均指向同一块内存）。例如，假设我们的unique_ptr在超出作用域时能正确清理其数据。请考虑以下代码块：

```cpp
int main() 
{
  unique_ptr<int> ptr1 = make_unique<int>(5);

  // ptr1 points to 5 (dynamically allocated on the heap)

  {

    unique_ptr<int> ptr2 = ptr1; // shallow copy

  } // <-- data for ptr2 deallocated here

  std::cout << *ptr1 << std::endl;
  return 0;
}
```

Since `ptr1` and `ptr2` point to the same memory, when `ptr2` goes out of scope, it takes `ptr1`'s data with it! As a result, `*ptr1` is undefined behaviour.

On the other hand, we should still be able to **move** a `unique_ptr`. Recall that move semantics allows us to take ownership of an object's resources without making an expensive copy. Moving a unique pointer is valid because it preserves the uniqueness of the pointer — at any point in time, we still have only one pointer to the underlying memory. We simply change who (what variable) owns that memory.

In order to achieve these goals — automatic deallocation of memory, no copying, and move semantics — we must implement some special member functions on the `unique_ptr` class. **Specifically, implement the following SMFs:**

由于ptr1和ptr2指向同一块内存，当ptr2超出作用域时，它会将ptr1的数据一同带走！因此，*ptr1属于未定义行为。
另一方面，我们仍然应该能够移动unique_ptr。回想一下，移动语义允许我们在不进行昂贵复制的情况下获取对象资源的所有权。移动unique指针是有效的，因为它保留了指针的唯一性——在任何时刻，我们仍然只有一块指向底层内存的指针。我们只需改变哪个（哪个变量）拥有那块内存。
为了实现这些目标——自动释放内存、禁止复制以及支持移动语义——我们必须在unique_ptr类中实现一些特殊成员函数。具体来说，需要实现以下特殊成员函数：

* `~unique_ptr()`: Deallocates the pointer's memory
* `unique_ptr(const unique_ptr& other)`: Copies a unique pointer. Should be deleted.
* `unique_ptr& operator=(const unique_ptr& other)`: Copy assigns a unique pointer. Should be deleted.
* `unique_ptr(unique_ptr&& other)`: Moves a unique pointer.
* `unique_ptr& operator=(unique_ptr&& other)`: Move assigns a unique pointer.

After implementing the above functions, you should be passing all of the autograder tests for **Part 1**.

> [!IMPORTANT]  
> ##### `short_answer.txt`  
> **Q2:** When implementing move semantics for a `unique_ptr`, for example in the move constructor `unique_ptr(unique_ptr&& other)`, it is essential that we set the underlying pointer of the `other` parameter to `nullptr` before exiting the function. Explain in your own words what problem would arise if we did not.

## Part 2: Using `unique_ptr`

Now that we have a `unique_ptr` implementation, let's use it! Take a look at `main.cpp`. We have given you a complete implementation of a singly-linked list (`ListNode`) that utilizes `unique_ptr` to ensure that all nodes in the list get deallocated properly. For example, this code produces the following output:

既然我们已经有了unique_ptr的实现，就来使用它吧！看看main.cpp。我们为你提供了一个单链表（ListNode）的完整实现，该实现利用unique_ptr确保列表中的所有节点都能被正确释放。例如，这段代码会产生以下输出：

```cpp
int main()
{

  auto head = cs106l::make_unique<ListNode<int>>(1);
  head->next = cs106l::make_unique<ListNode<int>>(2);
  head->next->next = cs106l::make_unique<ListNode<int>>(3);

  // memory of head:
  //
  // head -> (1) -> (2) -> (3) -> nullptr
  //
  //

} // <- `head` destructed here!

// Output:
// Constructing node with value '1'
// Constructing node with value '2'
// Constructing node with value '3'
// Destructing node with value '1'
// Destructing node with value '2'
// Destructing node with value '3'
```

Notice that we didn't have to make any calls to `delete`! The RAII behaviour of `unique_ptr` guarantees that all memory in the list is deallocated recursively. When `head` goes out of scope, it calls the destructor of node `(1)`, which calls the destructor of `(2)`, which calls the destructor of `(3)`. 

> [!IMPORTANT]  
> ##### `short_answer.txt`  
> **Q3:** This method of recursive deallocation through RAII works great for small lists, but may pose a problem for longer lists. Why? Hint: what is the limit for how "deep" a recursive function's call stack can grow?

**Your task is to implement the function `create_list` which converts a `std::vector<T>` into a `unique_ptr<ListNode<T>>`.** The order of elements in the vector should be preserved in the list, and `nullptr` should be returned for an empty vector. There are many ways you could go about this; one is to construct the list in reverse (starting at the tail and working towards the head). **Note that you must use the `cs106l::unique_ptr` under the `cs106l` namespace, and not the `std::unique_ptr`!** Here is an algorithm you should follow in your implementation:

1. Initialize a `cs106l::unique_ptr<ListNode<T>> head = nullptr`.
2. Iterate through the `std::vector` **backwards.** For each element in the vector:
    - 2a. Create a new `cs106l::unique_ptr<ListNode<T>> node` whose value is the element in the vector.
    - 2b. Set `node->next` to `head`.
    - 2c. Set `head` to `node`
3. Finally, return `head`

> [!IMPORTANT]  
> ##### `short_answer.txt`  
> **Q4.** In your implementation of points 2b and 2c, you may have a hard time getting the compiler to allow you to assign, for example, `node->next` to `head` as it will complain that there is no copy assignment operator. That is exactly right, as `unique_ptr` cannot be copied as we discussed previously!
>
> In order to get the behaviour we want, we must force the compiler to **move assign** `head` into `node->next` rather than copy assign. Recall from the move semantics lecture that we can do this by writing `node->next = std::move(head)`.
>
> What does `std::move` do in this context? Why is it safe to use `std::move` and move semantics here?

> [!NOTE]  
> Be careful of trying to use `size_t` as an index while looping backwards through a vector. `size_t` can only be a non-negative integer, and attempting to go below zero while checking the for loop bounds can lead to unexpected behaviour.
> To fix this issue, try using an `int` instead.

Once you've implemented `create_list`, we can now create a list and print it out. For brownie points, take a look at the `map_list()` and `linked_list_example()` functions which together call your `create_list` function and print out its elements each on their own line. At this point, you should pass all of the tests in **Part 2**.

## 🚀 Submission Instructions

If you pass all tests, you are ready to submit! To submit the assignment:
1. Please complete the feedback form [at this link](https://forms.gle/uHr3J8Vm3gECkZpm9). 
2. Submit your assignment on [Paperless](https://paperless.stanford.edu)!

Your deliverable should be:

- `unique_ptr.h`
- `main.cpp`
- `short_answer.txt`

You may resubmit as many times as you'd like before the deadline.
