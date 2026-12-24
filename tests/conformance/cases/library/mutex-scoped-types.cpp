/* cf-test
purpose = "Only a one-argument scoped lock publishes its mutex type and all ownership wrappers reject copying."
clauses = ["thread.lock.scoped", "thread.lock.guard", "thread.lock.unique", "thread.lock.shared", "version.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
#include <shared_mutex>
#include <type_traits>
#include <version>
template <class T>
concept HasMutex = requires { typename T::mutex_type; };
static_assert(!HasMutex<std::scoped_lock<>>);
static_assert(HasMutex<std::scoped_lock<std::mutex>>);
static_assert(!HasMutex<std::scoped_lock<std::mutex, std::timed_mutex>>);
static_assert(!std::is_copy_constructible_v<std::unique_lock<std::mutex>>);
static_assert(
    !std::is_copy_constructible_v<std::shared_lock<std::shared_mutex>>);
static_assert(!std::is_move_constructible_v<std::lock_guard<std::mutex>>);
static_assert(__cpp_lib_scoped_lock == 201703L);
static_assert(__cpp_lib_shared_mutex == 201505L);
static_assert(__cpp_lib_shared_timed_mutex == 201402L);
int main() { return 42; }
