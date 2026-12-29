#include "memo.h"

/* 16 往事如烟。接口、结构体和边界条件见 memo.h。 */
int memo_append(Memo *book, Dialogue line) {
    /* TODO 先验证容量和人物编号，再分配索引结点。 */
    int who = line.speaker;
    
    return 0;
}

int memo_contains(const char *text, const char *word) {
    /* TODO 空关键词匹配全部。允许 strstr，推荐尝试 BF。 */
    return 0;
}

int memo_find(const Memo *book, int speaker, int chapter, const char *word, int out[]) {
    /* TODO 全部人物倒序扫描，指定人物沿对应的单链表查找。 */
    return 0;
}

void memo_context(const Memo *book, int id, int range[2]) {
    /* TODO 从原表的 id 向两边展开，不跨章节或场景。 */
    range[0] = range[1] = id;
}

void memo_clear(Memo *book) {
    /* TODO 逐条拆链，释放前保存 next。 */
}
