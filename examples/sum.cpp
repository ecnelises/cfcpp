constexpr int sum(int n) {
    int answer = 0;
    for (int i = 1; i <= n; ++i)
        answer += i;
    return answer;
}
static_assert(sum(9) == 45);
int main() {
    return sum(9);
}
