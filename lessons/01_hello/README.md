# 레슨 01. 빌드·실행, iostream, namespace

## 1. Hello World: C vs C++

```c
// C
#include <stdio.h>
int main(void) {
    printf("룰 %d개\n", 3);
    return 0;
}
```

```cpp
// C++
#include <iostream>
int main() {
    std::cout << "룰 " << 3 << "개" << std::endl;
    return 0;
}
```

| | C | C++ |
|---|---|---|
| 헤더 | `<stdio.h>` | `<iostream>` (확장자 없음) |
| 출력 | `printf("%d", n)` 서식 지정자 | `std::cout << n` 타입을 컴파일러가 알아서 판단 |
| 입력 | `scanf("%d", &n)` 주소 필요 | `std::cin >> n` 주소(&) 필요 없음 |
| 컴파일러 | `gcc` | `g++` |
| 파일 확장자 | `.c` | `.cpp` |

- `<<`는 "왼쪽으로 흘려보낸다"는 뜻. 여러 개를 이어 붙일 수 있음.
- `std::endl`은 줄바꿈 + 버퍼 비우기(flush). 그냥 줄바꿈만 필요하면 `'\n'`이 더 빠름.
- C의 `printf`도 C++에서 그대로 쓸 수 있음 (`<cstdio>` 포함). C 헤더는 `<stdio.h>` → `<cstdio>`처럼 앞에 c를 붙이고 .h를 뗀 이름으로 씀.

## 2. namespace (이름 공간)

`std::cout`의 `std::`는 "표준 라이브러리(std)라는 이름 공간 안의 cout"이라는 뜻.

C에서는 이름 충돌을 피하려고 `hash_table_insert`, `uds_send`처럼 접두어를 붙였음.
C++은 이걸 문법으로 지원함 → `std::`, `engine::` 같은 이름 공간.

```cpp
using namespace std;   // 이후 std:: 생략 가능
cout << "hi\n";
```

- 짧은 연습 코드에서는 써도 됨.
- **헤더 파일(.h)에서는 쓰지 말 것** — 그 헤더를 include하는 모든 파일에 퍼져서 이름 충돌 위험.
- 이 저장소에서는 `std::`를 붙이는 습관으로 진행.

## 3. 빌드·실행

```bash
g++ -std=c++17 -Wall -Wextra hello.cpp -o hello
./hello
```

- `-std=c++17` : C++17 표준으로 컴파일
- `-Wall -Wextra` : 경고 최대한 켜기 (C에서도 쓰던 옵션)
- `-o hello` : 실행 파일 이름

## 4. 연습문제

1. `hello.cpp` — 아래 출력이 나오게 작성 (printf 버전 1줄 + cout 버전 1줄)
   ```
   C 방식: 룰 3개
   C++ 방식: 룰 3개
   ```
2. `rule_input.cpp` — 도메인과 정책 번호를 입력받아 결과 출력
   ```
   도메인 입력: google.com
   정책 입력(0=허용, 1=차단): 1
   google.com → 차단
   ```
   - 문자열 변수는 `std::string domain;` 으로 선언 (`#include <string>`, 자세한 건 레슨 03)
3. (도전) 2번을 고쳐서 먼저 개수 N을 입력받고, 도메인·정책 N쌍을 입력받아 차단 개수를 출력

## 5. 확인 질문

1. `scanf("%d", &n)`에는 `&`가 필요한데 `std::cin >> n`에는 왜 필요 없을까? (레슨 02의 "참조"와 연결됨)
2. `std::endl`과 `'\n'`의 차이는? 패킷마다 로그를 찍는 엔진이라면 어느 쪽을 써야 할까?
3. 헤더 파일에 `using namespace std;`를 쓰면 왜 안 될까?

## 6. 면접용 한 줄

> "C에서는 함수 이름에 접두어를 붙여 충돌을 피했는데, C++은 namespace로 이를 문법 차원에서 지원합니다.
> 입출력도 printf의 서식 지정자 대신 타입을 컴파일러가 판단하는 스트림을 써서 서식 실수가 줄어듭니다."
