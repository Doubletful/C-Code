//LeetCode    202.快乐数

//一二三方法共用函数
int get_sum(int n)
{
    int sum = 0;
    while (n)
    {
        sum += (n % 10) * (n % 10);
        n /= 10;
    }
    return sum;
}

//方法一：哈希判断


//方法二：数学
bool isHappy(int n) {
    while (n != 1)
    {
        if (n == 4 || n == 16 || n == 37 || n == 58 || n == 89 || n == 145 || n == 42 || n == 20)
            return false;
        n = get_sum(n);
    }
    return true;
}

//方法三：快慢指针
