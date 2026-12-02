---
title: "c++"
author: "Ksenia Prybylskaya"
format: html
editor: visual
---

The libraries needed

```{Rcpp}
#include <iostream>
#include <fstream>
#include <string>

#include <sstream> //optionally
```

#### Open file

```{Rcpp}
    ifstream file("example.txt");

    if (!file.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }
```

## Read from a file

#### 1. Char by char // get(ch)

```{Rcpp}
    string content;
    char ch;

    while (file.get(ch)) {
        content += ch;
    }
```

#### 2. Line by line // getline(file, line)

```{Rcpp}
using namespace std;

int main() {
    string line;

    while (getline(file, line)) { 
        cout << line << endl;
    }

    file.close();

    return 0;
}
```

#### 3. The whole text at once // stringstream + file.rdbuf()

```{Rcpp}

stringstream buffer;

buffer << file.rdbuf();


string content = buffer.str();

cout << content << endl;
```
