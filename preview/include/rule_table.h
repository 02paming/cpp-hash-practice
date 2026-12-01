#pragma once
#include <cstddef>

// 도메인에 붙는 정책 (C의 #define / int 대신 타입이 있는 enum)
enum class Policy { Allow, Block };

// 1단계: C의 table_init()/table_free() 짝을 생성자/소멸자로 옮긴 체이닝 해시 테이블
class RuleTable {
public:
    explicit RuleTable(std::size_t bucket_count);  // = table_init()
    ~RuleTable();                                  // = table_free(), 자동 호출

    // 복사 금지: 복사되면 두 객체가 같은 메모리를 두 번 해제(double free)하게 됨
    RuleTable(const RuleTable&) = delete;
    RuleTable& operator=(const RuleTable&) = delete;

    void insert(const char* domain, Policy policy);  // 있으면 정책만 갱신
    bool find(const char* domain, Policy& out) const;
    bool remove(const char* domain);
    std::size_t size() const { return size_; }

private:
    struct Node {
        char* domain;
        Policy policy;
        Node* next;
    };

    std::size_t index_of(const char* domain) const;

    Node** buckets_;
    std::size_t bucket_count_;
    std::size_t size_;
};
