/* cf-test
purpose = "An atomic reference to a byte performs a read-modify-write without changing adjacent objects."
clauses = ["atomics.ref.int","atomics.ref.ops"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
    alignas(8) unsigned char data[4] = {4, 8, 16, 32};
    {
        std::atomic_ref<unsigned char> a(data[1]);
        if (a.exchange(40) != 8) return 1;
        if (a.fetch_add(2) != 40) return 2;
    }
    return data[0] == 4 && data[2] == 16 && data[3] == 32 ? data[1] : 3;
}
