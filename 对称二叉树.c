//LeetCode    101.对称二叉树

//方法一：递归遍历
bool isSameTree(struct TreeNode* p, struct TreeNode* q)
{
    if (!p || !q)
        return p == q;
    return p->val == q->val && isSameTree(p->left, q->right) && isSameTree(p->right, q->left);
}
bool isSymmetric(struct TreeNode* root) {
    if (!root)
        return true;
    return isSameTree(root->left, root->right);
}
