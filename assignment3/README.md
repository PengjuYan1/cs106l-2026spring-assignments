<p align="center">
  <img src="docs/bjarne.jpg" alt="Bjarne Stroustrup writing the declaration of a class on a whiteboard" />
</p>

# Assignment 3: Make a Class

## 我的实现记录

完成日期：2026-07-14

本次作业主要练习了 Lecture 7 和 Lecture 8 的内容：

- class 的声明和实现分离
- private member fields
- private member function
- constructor overloading
- default constructor
- member initializer list
- getter / setter
- const-correctness
- `this` 和成员变量/参数命名冲突
- 编译多个 `.cpp` 文件

### 实现内容

我实现了一个 `StudySession` 类，用来表示一次学习记录：

```text
course_name: 课程名
topic: 学习主题
minutes: 学习时长
completed: 是否完成
```

类声明放在 `class.h`，函数定义放在 `class.cpp`。

核心接口：

```cpp
class StudySession {
private:
    std::string course_name;
    std::string topic;
    int minutes;
    bool completed;

    bool isValidMinutes(int value) const;

public:
    StudySession();
    StudySession(std::string course_name, std::string topic, int minutes);

    std::string getTopic() const;
    int getMinutes() const;
    bool isCompleted() const;

    void setMinutes(int value);
    void markCompleted();
    void renameTopic(std::string new_topic);
};
```

`isValidMinutes` 是 private helper function，用来保证学习时长在合理范围：

```cpp
bool StudySession::isValidMinutes(int value) const {
    return value >= 0 && value <= 600;
}
```

带参数 constructor 使用 initializer list，并通过 `setMinutes` 复用校验逻辑：

```cpp
StudySession::StudySession(std::string course_name, std::string topic, int minutes)
    : course_name{course_name},
      topic{topic},
      minutes{0},
      completed{false}
{
    setMinutes(minutes);
}
```

`sandbox.cpp` 中创建并使用了一个对象：

```cpp
StudySession session{"CS106L", "Inheritance", 90};
session.setMinutes(100);
session.markCompleted();
```

### 遇到的问题和解决方案

1. 默认构造函数必须实现

A3 要求有 parameterless constructor，所以只声明：

```cpp
StudySession();
```

还不够，必须在 `class.cpp` 中定义：

```cpp
StudySession::StudySession()
    : course_name{"cs106l"},
      topic{"Unknown"},
      minutes{0},
      completed{false}
{}
```

2. 参数和成员变量同名时要注意作用域

一开始容易写成：

```cpp
if (!isValidMinutes(minutes)) minutes = 0;
```

如果这里的 `minutes` 是参数，那么修改它不会修改对象成员。更清晰的写法是先把成员 `minutes` 初始化为 `0`，然后调用 setter：

```cpp
setMinutes(minutes);
```

3. setter 应该检查新传入的值

错误方向：

```cpp
if (!isValidMinutes(minutes)) minutes = 0;
```

这里检查的是旧成员值。正确方向是检查参数：

```cpp
if (isValidMinutes(value)) {
    minutes = value;
} else {
    minutes = 0;
}
```

4. 编译时必须包含 `class.cpp`

错误命令：

```sh
g++ -std=c++20 main.cpp -o main
```

这会导致 linker error：

```text
undefined reference to StudySession::...
```

因为 `class.h` 只有声明，`class.cpp` 才有函数定义。

正确命令：

```sh
g++ -std=c++20 main.cpp class.cpp -o main
```

### 运行方式

```sh
conda activate cs106l
cd assignment3
g++ -std=c++20 main.cpp class.cpp -o main
./main
```

`./main` 会运行 `sandbox()`，然后自动执行 autograder。

---

## Original Assignment README

Due Friday May 1st at 11:59PM

## Overview

<pre>
(\_/)
(•x•) <b>Howdy</b>
(<☕)
</pre>

Now that we've learned about classes, it’s time for you to make your own! Have fun with this, let the creative juices flow. Your class can represent anything, and feel free to make more than one if you'd like. There are some requirements though. As long as you meet these requirements, you’ll get credit for this assignment! 🙂

There are four files you'll work with for this assignment:

* `class.h` - This is the header file for your class, where the class **declaration** will go.
* `class.cpp` - This is the `.cpp` file for your class, where the class **definition** will go.
* `sandbox.cpp` - You'll construct an instance of your class here.
* `short_answer.txt` - You'll answer a few short answer questions here.

To download the starter code for this assignment, please see the instructions for [**Getting Started**](../README.md#getting-started) on the course assignments repository.

## Running your code

To run your code, first you'll need to compile it. Open up a terminal (if you are using VSCode, hit <kbd>Ctrl+\`</kbd> or go to **Terminal > New Terminal** at the top). Then make sure that you are in the `assignment3/` directory and run:

```sh
g++ -std=c++20 main.cpp class.cpp -o main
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
> g++ -static-libstdc++ -std=c++20 main.cpp class.cpp -o main
> ```
>
> in order to see output. Also, the output executable may be called `main.exe`, in which case you'll run your code with:
>
> ```sh
> ./main.exe
> ```

## Part 1: Making your class

Let your creative juices flow! Fill in `class.h` and `class.cpp` to create your own custom class. Please refer to the relevant slides from Tuesday's lecture on classes for more information. Your class can represent pretty much anything you want, as long as it meets the following requirements.

> [!IMPORTANT]
> ### Class Requirements
>
> Your class must:
> 1. Have a custom constructor taking **one or more** parameters.
> 2. Have a default (parameterless) constructor (i.e. constructor overloading).
> 3. Have one or more private member fields (i.e. variables).
> 4. Have one or more private member functions.
>     - Remember, private functions are like what happens underneath the hood of your car! They are a necessary part of the implementation of a class, but shouldn't be exposed in the public interface. Try to think of a private member function that logically makes sense in the context of your class.
> 5. Have **at least one** public getter function for one of the private fields.
>     - E.g. if `int data` is the field, you must have a function called `get_data` or `getData` with the signature <pre lang="cpp">int getData();</pre>
>     - The getter function should also be marked `const`. Refer to Thursday's lecture on `const` correctness if you are unfamiliar!
> 6. Have at least one public setter function for one of the private fields.
>     - E.g. if `int data` is the field, you must have a function called `set_data` or `setData` with the signature <pre lang="cpp">void setData(int value);</pre>

Note that this is the bare minimum to get credit for the assignment. Please feel free to go above and beyond these requirements or create more than one class if you want extra practice!

> [!NOTE]
> For brownie points, you can choose to create a class template instead of a regular class using the `template <typename T>` notation discussed on Thursday's lecture. This is totally optional!
>
> Note that if you do decide to create a class template, you **must remove class.cpp
> from the compilation command.** For example, on Mac/Linux, the compilation
> command will be:
>
> ```sh
> g++ -std=c++20 main.cpp -o main
> ```
> 
> Remember to also swap the includes so that the `.h` file includes the `.cpp`
> file at the end of the file, as discussed in Thursday's lecture.

Now that you've created your class, let's actually use it. **Inside of the `sandbox` function in `sandbox.cpp`, construct an instance of your class!** You can do so however you like (call default constructor, use uniform initialization, etc.).

To see if you did everything correctly, compile and run your code! The autograder will give you feedback on your class and check if it meets the specifications above.

## Part 2: Short answer questions

Please answer the following questions inside `short_answer.txt`. We expect about 2-3 sentences per question.

> [!IMPORTANT]
> `short_answer.txt`
> - **Q1:** What’s const-correctness and why is it important?
> - **Q2:** Is your class const-correct? How do you know?

## 🚀 Submission Instructions

To submit the assignment:
1. Please complete the feedback form [at this link](https://forms.gle/GmhzW9NycQ44hyF86). 
2. Submit your assignment on [Paperless](https://paperless.stanford.edu)!

Your deliverable should be:

* `class.h`
* `class.cpp`
* `sandbox.cpp`
* `short_answer.txt`

You may resubmit as many times as you'd like before the deadline.
