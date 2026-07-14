<p align="center">
  <img src="docs/marriage_pact.png" alt="Marriage Pact Logo" />
</p>

# Assignment 2: Marriage Pact

## 我的实现记录

完成日期：2026-07-14

本次作业主要练习了 Lecture 5 和 Lecture 6 的内容：

- `std::unordered_set`
- `std::queue`
- iterator 遍历容器
- pointer 保存容器中元素的地址
- `const std::string*`
- `std::ifstream` 和 `std::getline`
- 返回值、引用、局部变量生命周期

### 实现思路

`get_applicants` 负责读取 `students.txt`，把每一行学生姓名放入 `std::unordered_set<std::string>`：

```cpp
std::unordered_set<std::string> get_applicants(const std::string& filename) {
  std::ifstream file(filename);
  std::unordered_set<std::string> names;
  std::string name;

  while (getline(file, name)) {
    if (!name.empty()) {
      names.insert(name);
    }
  }

  return names;
}
```

这里选择 `unordered_set`，因为本题不要求按照姓名排序，只需要保存所有唯一申请者，并在后面遍历和查找。

`get_initials` 用来从姓名中取 initials：

```text
Pengju Yan -> PY
Alice Bob  -> AB
```

`find_matches` 遍历所有学生，如果某个学生的 initials 和 `kYourName` 一样，就把这个学生在 set 中的地址放进 `std::queue<const std::string*>`。

关键写法：

```cpp
p.push(&(*it));
```

这里：

```text
it     是 iterator，表示当前元素的位置
*it    是当前元素，也就是 std::string
&(*it) 是当前元素的地址，类型是 const std::string*
```

`get_match` 从 queue 中选出一个最终匹配对象。我这里先跳过前一半候选人，然后取当前队首：

```cpp
size_t skip = matches.size() / 2;

for (size_t i = 0; i < skip; ++i) {
  matches.pop();
}

return *matches.front();
```

如果 queue 为空，则返回题目要求的：

```text
NO MATCHES FOUND.
```

### 遇到的问题和解决方案

1. `get_applicants` 不能返回局部变量引用

错误方向：

```cpp
std::unordered_set<std::string>& get_applicants(...)
```

函数里的 `names` 是局部变量，函数结束后会被销毁。返回它的引用会产生 dangling reference。

正确方向：

```cpp
std::unordered_set<std::string> get_applicants(const std::string& filename)
```

直接按值返回。现代 C++ 会通过返回值优化和 move 降低复制成本。

2. Part 1 不应该提前筛选 initials

一开始容易把 `get_applicants` 写成只保存和自己首字母相同的人：

```cpp
if (name[0] == kYourName[0]) {
  names.insert(name);
}
```

但 README 要求 Part 1 读取所有申请者。initials 筛选应该放在 Part 2 的 `find_matches`。

3. `queue<const std::string*>` 里不能 push iterator

错误写法：

```cpp
p.push(it);
```

`it` 的类型是 `std::unordered_set<std::string>::iterator`，但 queue 需要的是 `const std::string*`。

正确写法：

```cpp
p.push(&(*it));
```

4. `get_match` 返回的是 `std::string`，不能直接返回指针

错误方向：

```cpp
return matches.back();
```

`matches.back()` 的类型是 `const std::string*`，函数返回类型是 `std::string`。

正确方向：

```cpp
return *matches.front();
```

或者根据自己的选择逻辑返回某个指针解引用后的字符串。

5. 空匹配时字符串必须和题目一致

题目和 autograder 期望：

```text
NO MATCHES FOUND.
```

最后有句号。

### 运行方式

```sh
conda activate cs106l
cd assignment2
g++ -std=c++20 main.cpp -o main
./main
```

`./main` 会执行程序并自动运行 autograder。

---

## Original Assignment README

Due Friday, April 24th at 11:59PM

## Overview

Happy assignment 2! This is meant to be a very short and sweet bit of practice to get you started working with the STL's containers and pointers.

These are the files you need to care about:

- `main.cpp`: All your code goes here 😀!
- `short_answer.txt`: Short answer responses go here 📝!

To download the starter code for this assignment, please see the instructions for [**Getting Started**](../README.md#getting-started) on the course assignments repository.

## Running your code

To run your code, first you'll need to compile it. Open up a terminal (if you are using VSCode, hit <kbd>Ctrl+\`</kbd> or go to **Terminal > New Terminal** at the top). Then make sure that you are in the `assignment2/` directory and run:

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

## Part 0: Setup

Welcome to the Marriage Pact! Before you begin, we'll need to know your name. Please change the constant `kYourName` at the top of `main.cpp` from `"STUDENT TODO"` to your full name (with a space between first and last).

## Part 1: Get all applicants

You’ve been waiting for days to get your Marriage Pact initials this year, and they’ve finally arrived in your inbox! This year, they’re implementing a new rule: your match MUST share your own initials to be eligible. However, even after talking about it for hours with your friends, you have no idea who your match could be! There are thousands of students on campus, and you can’t just go through the whole roster by hand to draft up a list of your potential soulmates. Fortunately enough for you, you’re in CS106L, and you remember that C++ has a pretty quick method of going through collected, similar information – containers!

We’ve included a `.txt` file of all of the (fictional) students who signed up for The Marriage Pact this year (`students.txt`). Each line includes the first and last name of the student. You will first write the function `get_applicants`:

> [!IMPORTANT]
>
> ### `get_applicants`
>
> From the `.txt` file, parse all of the names into a set. Each line contained in the file named `filename` is a single applicant's name. In your implementation, you are free to choose between an ordered (`std::set`) and unordered set (`std::unordered_set`) as you wish! If you do choose to use an unordered set, please change the relevant function definitions!

Additionally, please answer the following short answer question in `short_answer.txt`:

> [!IMPORTANT]
>
> ### `short_answer.txt`
>
> **Q1:** It is your choice to use either an ordered or unordered set. In a few sentences, what are some of the tradeoffs between the two? Additionally, please give an example (that has not been shown in lecture) of a valid hash function that could be used to hash student names for an unordered set.

> [!NOTE]
> All names appearing in this assignment are fictitious. Any resemblance to real persons, living or dead, is purely coincidental.

## Part 2: Find matches

Great detective work! Now that you’ve narrowed down your list of potential soulmates, it’s time to put it to the test. After a long day of acapella and consulting club meetings, you return to your dorm to learn from your roommate that there is a mixer for Marriage Pact matches at Main Quad that night! Your best chance of finding true love is imminent — if only you can get out of your Ultimate Frisbee practice. Quickly, you decide to interview everyone who shares your initials at the mixer, and you get to work coding up a function that will compile the order for you automatically.

For this section, you will write the functions `find_matches` and `get_match`:

> [!IMPORTANT]
>
> ### `find_matches`
>
> From the set `students` (generated in the previous part), take all names that share initials with the parameter `name` and place pointers to them in a new `std::queue`.
>
> - If you’re having trouble figuring out how to iterate through a set, it could be helpful to look back over [Thursday’s lecture on iterators and pointers](https://office365stanford-my.sharepoint.com/:p:/g/personal/jtrb_stanford_edu/EbOKUV784rBHrO3JIhUSAUgBvuIGn5rSU8h3xbq-Q1JFfQ?e=BlZwa7).
> - You will need to be familiar with the operations of a `std::queue` for this part. Take a look at cppreference's documentation [here](https://en.cppreference.com/w/cpp/container/queue).
> - Hint: It might help to define a helper function that computes the initials of some student's name. Then you can use that helper function to compare the initials of `name` with the initials of each name in `students`.

From here please implement the function `get_match` to find your “one true match.”:

> [!IMPORTANT]
>
> ### `get_match`
>
> Gets your “one true match” from the queue of all possible matches. This can be determined as you see fit; choose some method of acquiring one student from the queue, ideally something with a bit more thought than a single `pop()`, but it doesn’t have to be particularly complicated! Consider random values or other methods of selection.
>
> If your initials have no matches in the dataset, print `“NO MATCHES FOUND.”` Better luck next year 😢

Afterwards, answer the following question in `short_answer.txt`:

> [!IMPORTANT]
>
> ### `short_answer.txt`
>
> **Q2:** Note that we are saving pointers to names in the queue, not names themselves. Why might this be desired in this problem? What happens if the original set where the names are stored goes out of scope and the pointers are referenced?

## 🚀 Submission Instructions

To submit the assignment:
1. Please complete the feedback form [at this link](https://forms.gle/Zv27LwmtCPz88Kg46). 
2. Submit your assignment on [Paperless](https://paperless.stanford.edu)!

Your deliverable should be:

- `main.cpp`
- `short_answer.txt`

You may resubmit as many times as you'd like before the deadline.
