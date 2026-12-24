/* cf-test
purpose = "Observe both earlier and later thread-local destructors before notification."
clauses = ["thread.condition.nonmember", "basic.stc.thread"]
mode = "run"
result = 42
hosted = true
*/
#include <condition_variable>
#include <thread>
struct State {
  std::condition_variable cv;
  std::mutex m;
  int value = 0;
};
struct Finish {
  State *state;
  int digit;
  ~Finish() { state->value = state->value * 10 + digit; }
};
void worker(State &state) {
  std::unique_lock hold(state.m);
  static thread_local Finish before{&state, 2};
  (void)before;
  std::notify_all_at_thread_exit(state.cv, std::move(hold));
  static thread_local Finish after{&state, 4};
  (void)after;
}
int main() {
  State state;
  std::unique_lock hold(state.m);
  std::thread t([&] { worker(state); });
  state.cv.wait(hold, [&] { return state.value != 0; });
  int n = state.value;
  t.join();
  return n;
}
