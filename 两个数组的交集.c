//LeetCode    349.两个数组的交集

//方法一：排序后判断
int cmp(const void* p1, const void* p2)
{
    return *(int*)p1 - *(int*)p2;
}
int* intersection(int* nums1, int nums1Size, int* nums2, int nums2Size, int* returnSize) {
    qsort(nums1, nums1Size, sizeof(int), cmp);
    qsort(nums2, nums2Size, sizeof(int), cmp);
    int* ans = malloc(sizeof(int) * (nums1Size + nums2Size));
    *returnSize = 0;
    int i = 0, j = 0;
    while (i < nums1Size && j < nums2Size)
    {
        if (nums1[i] == nums2[j])
        {
            if (!(*returnSize) || nums1[i] != ans[(*returnSize) - 1])
                ans[(*returnSize)++] = nums1[i];
            i++;
            j++;
        }
        else if (nums1[i] < nums2[j])
            i++;
        else
            j++;
    }
    return ans;
}

//方法二：哈希判断
int* intersection(int* nums1, int nums1Size, int* nums2, int nums2Size, int* returnSize) {
    int hash[1001] = {0};
    for (int i = 0; i < nums1Size; i++)
    {
        hash[nums1[i]]++;
    }
    int* ans = malloc(sizeof(int) * (nums1Size + nums2Size));
    int idx = 0;
    for (int i = 0; i < nums2Size; i++)
    {
        if (hash[nums2[i]])
            ans[idx++] = nums2[i];
        hash[nums2[i]] = 0;
    }
    *returnSize = idx;
    return ans;
}
