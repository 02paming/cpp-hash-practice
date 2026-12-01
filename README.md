# cpp-hash-practice

C로 만든 사내망 접근 통제 엔진([Captive](https://github.com/02paming/Captive)의 `pcap_engine`)을
C++로 옮기면서 C++을 기초부터 공부하는 기록입니다.

## 커리큘럼

| Part | 레슨 | 엔진과의 연결 |
|---|---|---|
| 1. 기초 문법 | 01 빌드·실행, `iostream`, `namespace` | — |
| | 02 참조(`&`) vs 포인터, `const` | 함수 인자 전달 |
| | 03 `std::string` | 도메인 문자열 |
| | 04 `std::vector`, 범위 for | 도메인 목록 |
| | 05 오버로딩, 기본 인자, `enum class` | `block_type` → `Policy` |
| 2. 클래스·RAII | 06 `class`, `public`/`private` | `HashTable` 구조체 |
| | 07 생성자·소멸자 | `create_`/`free_hash_table` |
| | 08 `new`/`delete`, 복사 금지 | 이중 해제 방지 |
| | 09 `fstream` | `load_domains_from_txt` |
| | ✅ 엔진 1차: 체이닝 해시 테이블 클래스 | |
| 3. STL·스마트 포인터 | 10 `std::unordered_map` | 직접 만든 해시 vs STL |
| | 11 `unique_ptr`, `shared_ptr` | A/B 테이블 |
| | ✅ 엔진 2차: 2-Tier 룰 테이블 | |
| 4. 동시성 | 12 `std::thread`, 람다 | `pthread_create` |
| | 13 `mutex`, `lock_guard`, `shared_mutex` | unlock 누락 방지 |
| | 14 `std::atomic` | `__atomic_store_n` |
| | 15 `std::chrono` | 조회 0.17μs와 비교 |
| | ✅ 엔진 3차: 조회 N + 갱신 1 스레드, 벤치마크 | |
| 5. 엔진 포팅 | 16 CMake | |
| | 17 libpcap을 RAII 클래스로 감싸기 | |
| | 18 패킷 처리·스레드 구조 포팅 | |

## 폴더 구조

- `lessons/` — 레슨별 노트와 연습 코드
- `preview/` — 미리 만들어 본 `RuleTable`(레슨 7~8 이후 다시 읽어 볼 용도)
- `engine/` — 엔진 C++ 포팅 코드 (Part 2 이후)
