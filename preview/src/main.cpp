#include <cstdio>
#include "rule_table.h"

static void lookup(const RuleTable& table, const char* domain) {
    Policy p;
    if (table.find(domain, p)) {
        std::printf("  %-20s → %s\n", domain, p == Policy::Block ? "차단" : "허용");
    } else {
        std::printf("  %-20s → 룰 없음\n", domain);
    }
}

int main() {
    std::printf("== 1단계: RAII ==\n");
    {
        RuleTable table(1024);  // 생성자 호출 (C: table_init)
        table.insert("google.com", Policy::Allow);
        table.insert("malware.test", Policy::Block);
        table.insert("ads.example", Policy::Block);
        table.insert("ads.example", Policy::Allow);  // 같은 도메인 → 정책 갱신

        lookup(table, "google.com");
        lookup(table, "malware.test");
        lookup(table, "ads.example");
        lookup(table, "unknown.org");

        table.remove("malware.test");
        lookup(table, "malware.test");
        std::printf("  현재 룰 개수: %zu\n", table.size());

        std::printf("  -- 블록 끝: free를 안 불러도 소멸자가 자동 호출됨 --\n");
    }  // ← 여기서 ~RuleTable() 자동 호출

    std::printf("== main 종료 ==\n");
    return 0;
}
