#include "tree.h"

/* 04 昆仑镜 · 镜纹解封。可在这里添加 static 辅助函数。 */

/* 判断 a、b 两棵子树是否互为镜像：根值相同，且 a 的左与 b 的右、a 的右与 b 的左分别相配。 */
static bool is_mirror(TreeNode *a, TreeNode *b) {
    if (a == NULL || b == NULL) {
        return a == b;
    }
    if (a->value != b->value) {
        return false;
    }
    return is_mirror(a->left, b->right) && is_mirror(a->right, b->left);
}

bool is_symmetric(TreeNode *root) {
    if (root == NULL) {
        return true;
    }
    return is_mirror(root->left, root->right);
}

/* 17 神农鼎 · 照方炼药。内部数据结构与算法由你设计。 */
int make_plan(const Recipe recipes[], int recipe_count,
              const Item inventory[], int item_count,
              int target, int quantity, CraftPlan *plan) {
    /* TODO 仅拟定计划，不改动行囊。 */
    return -2;
}

/* 17 · 批量炼制（必做） */
int max_batch(const Recipe recipes[], int recipe_count,
              const Item inventory[], int item_count, int target, int limit) {
    /* TODO 返回库存允许的最大份数，不超过 limit。 */
    return -2;
}

/* 17 · 自动配药（选做） */
int auto_plan(const Formula recipes[], int recipe_count,
              const Item inventory[], int item_count, int target, int out[AUTO_STEPS]) {
    /* TODO 一味药有多张方子时，找出可行的开炉顺序。 */
    return -2;
}
