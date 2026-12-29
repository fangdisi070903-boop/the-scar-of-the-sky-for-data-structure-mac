#include "linked_list.h"
#include <stdlib.h>
#include <limits.h>

/* 链表。在此实现接口，可添加 static 辅助函数。-2 表示尚未完成。 */

/* 01 封面选章，建立双向循环链表 */
int init_cover(ChapterMenu *menu, const int order[], int n) {
    if (menu == NULL) {
        return -1;
    }
    if (n <= 0 || order == NULL) {
        menu->current = NULL;
        return -1;
    }
    if (n > CHAPTERS) {
        return -1;
    }

    /* 按 order 给出的左右次序串成环：编号 i 使用 nodes[i]，其 id 为 i。 */
    for (int i = 0; i < n; i++) {
        int id = order[i];
        Chapter *node = &menu->nodes[id];
        node->id = id;
        node->prev = &menu->nodes[order[(i + n - 1) % n]];
        node->next = &menu->nodes[order[(i + 1) % n]];
    }

    menu->current = &menu->nodes[order[0]];
    return order[0];
}

/* 01 封面选章，响应左右方向键 */
int move_cover(ChapterMenu *menu, RingOp direction) {
    if (menu == NULL || menu->current == NULL) {
        return -1;
    }

    menu->current = (direction == LEFT) ? menu->current->prev : menu->current->next;
    return menu->current->id;
}

/* 02 初得宝物。带头结点的单链表，先查找，再决定合并还是尾插。 */
int bag_add(BagNode *head, int itemId, int quantity) {
    if (head == NULL || itemId < 0 || quantity <= 0) {
        return 0;
    }

    BagNode *tail = head;
    for (BagNode *p = head->next; p != NULL; p = p->next) {
        if (p->itemId == itemId) {
            /* 已有编号只累加数量，保留原结点与顺序；溢出则整次操作无效。 */
            if (quantity > INT_MAX - p->quantity) {
                return 0;
            }
            p->quantity += quantity;
            return 1;
        }
        tail = p;
    }

    BagNode *node = (BagNode *)malloc(sizeof *node);
    if (node == NULL) {
        return 0;
    }
    node->itemId = itemId;
    node->quantity = quantity;
    node->next = NULL;
    tail->next = node;
    return 1;
}

/* 03 行囊用药。消耗指定数量，用完时删除并释放结点。 */
int bag_consume(BagNode *head, int itemId, int quantity) {
    if (head == NULL || itemId < 0 || quantity <= 0) {
        return 0;
    }

    BagNode *prev = head;
    BagNode *p = head->next;
    while (p != NULL && p->itemId != itemId) {
        prev = p;
        p = p->next;
    }

    if (p == NULL || p->quantity < quantity) {
        return 0;
    }

    p->quantity -= quantity;
    if (p->quantity == 0) {
        /* 恰好用完，摘下结点并释放。 */
        prev->next = p->next;
        free(p);
    }
    return 1;
}

/* 10 保存游戏进度。复制人物状态和整条行囊链表，失败时保留原存档。 */
int save_game(SaveSlot *slot, const GameState *current) {
    /* TODO 在这里实现独立存档。 */
    return -2;
}

/* 14 并肩作战 */
int merge_cues(Cue pool[], int action, int sound) {
    return -2;
}
