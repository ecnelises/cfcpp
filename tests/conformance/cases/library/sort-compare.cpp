/* cf-test
purpose = "The comparison function determines the sorted order, including equivalent elements."
clauses = ["sort"]
mode = "run"
result = 0
*/
#include <algorithm>
int main() {
    int xs[] = {2, 7, -1, 3, 7};
    std::sort(xs, xs + 5, [](int x, int y) { return x > y; });
    return xs[0] == 7 && xs[1] == 7 && xs[2] == 3 && xs[3] == 2 && xs[4] == -1 ? 0 : 1;
}
