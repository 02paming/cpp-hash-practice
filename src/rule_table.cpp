#include "rule_table.h"
#include <cstdio>
#include <cstring>

RuleTable::RuleTable(std::size_t bucket_count)
    : buckets_(new Node*[bucket_count]()),  // () → 모든 버킷을 nullptr로 초기화 (calloc과 같음)
      bucket_count_(bucket_count),
      size_(0) {}

RuleTable::~RuleTable() {
    for (std::size_t i = 0; i < bucket_count_; ++i) {
        Node* cur = buckets_[i];
        while (cur) {
            Node* next = cur->next;
            delete[] cur->domain;
            delete cur;
            cur = next;
        }
    }
    delete[] buckets_;
    std::printf("  [~RuleTable] 룰 %zu개 해제 완료\n", size_);
}

// djb2 문자열 해시
std::size_t RuleTable::index_of(const char* domain) const {
    std::size_t h = 5381;
    for (const char* p = domain; *p; ++p) {
        h = h * 33 + static_cast<unsigned char>(*p);
    }
    return h % bucket_count_;
}

void RuleTable::insert(const char* domain, Policy policy) {
    std::size_t idx = index_of(domain);
    for (Node* cur = buckets_[idx]; cur; cur = cur->next) {
        if (std::strcmp(cur->domain, domain) == 0) {
            cur->policy = policy;
            return;
        }
    }
    Node* node = new Node;
    node->domain = new char[std::strlen(domain) + 1];
    std::strcpy(node->domain, domain);
    node->policy = policy;
    node->next = buckets_[idx];  // 버킷 맨 앞에 삽입
    buckets_[idx] = node;
    ++size_;
}

bool RuleTable::find(const char* domain, Policy& out) const {
    for (Node* cur = buckets_[index_of(domain)]; cur; cur = cur->next) {
        if (std::strcmp(cur->domain, domain) == 0) {
            out = cur->policy;
            return true;
        }
    }
    return false;
}

bool RuleTable::remove(const char* domain) {
    Node** link = &buckets_[index_of(domain)];
    while (*link) {
        Node* cur = *link;
        if (std::strcmp(cur->domain, domain) == 0) {
            *link = cur->next;
            delete[] cur->domain;
            delete cur;
            --size_;
            return true;
        }
        link = &cur->next;
    }
    return false;
}
