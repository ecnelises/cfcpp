// Standalone consumer. No CLI objects, host provider or target library.
#include "base/proposals.hpp"
#include "engine/engine.hpp"
#include <limits>
#include <stdexcept>

namespace {
using namespace cf;
void expect(bool ok, const char *message) {
  if (!ok)
    throw std::runtime_error(message);
}

struct FixtureServices final : GuestServices {
  std::optional<Time> clock(Clock kind, bool resolution) const override {
    if (resolution)
      return Time{0, 100};
    return Time{kind == Clock::Realtime ? 40 : 30, 0};
  }
  bool entropy(std::span<char> bytes) const override {
    if (bytes.size() != 1)
      return false;
    bytes[0] = 2;
    return true;
  }
};

void proposal_selection() {
  using namespace experimental;
  constexpr string_view left[]{"P5R0"}, right[]{"P1R0", "P2R0"};
  constexpr string_view cycle[]{"P4R0"}, missing[]{"P8R0"};
  const Proposal catalog[]{{"P1R0", "first", left},
                           {"P2R0", "second", left},
                           {"P3R0", "both", right},
                           {"P4R0", "cyclic", cycle},
                           {"P5R0", "common"},
                           {"P5R1", "revision"},
                           {"P6R0", "exclusive", {}, right},
                           {"P7R0", "missing", missing}};
  auto selected = resolve(catalog, {}, "P3R0");
  expect(selected &&
             *selected == vector<string>{"P1R0", "P2R0", "P3R0", "P5R0"},
         "dependency closure must be sorted and unique");
  expect(!resolve(catalog, {}, "P4R0") && !resolve(catalog, {}, "P7R0"),
         "invalid dependencies must fail");
  expect(!resolve(catalog, {"P6R0"}, "P3R0") &&
             !resolve(catalog, *selected, "P6R0") &&
             !resolve(catalog, {"P5R1"}, "P3R0"),
         "conflicts must apply in both orders and through dependencies");
  Dialect dialect{26, true};
  expect(dialect.enable("p1280r1") && !dialect.enable("P1280R2") &&
             dialect.proposals == vector<string>{"P1280R1"},
         "conflict must leave the active profile unchanged");
  expect(dialect.apply_resolution("cwg3189-20260519") &&
             dialect.apply_resolution("CWG3189-20260519") &&
             !dialect.apply_resolution("CWG3189-20260518") &&
             dialect.resolutions == vector<string>{"CWG3189-20260519"} &&
             dialect.applies("CWG3189-20260519") && dialect.enabled("P1280R1"),
         "dated issue selections must be canonical and independent of papers");
}

void fixed_calendar() {
  auto &clock = GuestServices::fixed();
  GuestServices::Calendar date;
  for (int days = -146097; days <= 146097; ++days) {
    int64_t t = int64_t(days) * 86400 - 1;
    expect(clock.local_time(t, date), "failed to read UTC");
    auto &v = date.fields;
    expect(v.tm_sec == 59 && v.tm_min == 59 && v.tm_hour == 23 &&
               v.tm_wday == ((days + 3) % 7 + 7) % 7 &&
               clock.make_time(date) == t,
           "incorrect UTC day boundary");
  }
  using Limit = std::numeric_limits<int>;
  for (int y : {Limit::min(), Limit::max()}) {
    auto &v = date.fields;
    v = {};
    v.tm_year = y;
    v.tm_mday = 1;
    auto start = clock.make_time(date);
    expect(start && v.tm_year == y && v.tm_yday == 0,
           "calendar limit did not round trip");
    expect(!clock.local_time(*start + (y < 0 ? -1 : 366 * 86400), date),
           "accepted an unrepresentable calendar year");
  }
  date.fields = {};
  date.fields.tm_year = 101;
  date.fields.tm_mday = 1;
  date.fields.tm_mon = -10;
  date.fields.tm_sec = -1;
  expect(clock.make_time(date) == 951868799 && date.fields.tm_year == 100 &&
             date.fields.tm_mon == 1 && date.fields.tm_mday == 29 &&
             date.fields.tm_yday == 59,
         "leap year normalization failed");
}

void guest_services(const Engine &engine) {
  MemoryProject project({{"services.cpp", R"(
struct Time { long sec, ns; };
struct Date { int sec, min, hour, day, month, year, weekday, yday, dst;
              long offset; const char *zone; };
extern "C" int clock_gettime(int, Time *);
extern "C" int clock_getres(int, Time *);
extern "C" int getentropy(void *, unsigned long);
extern "C" Date *localtime_r(const long *, Date *);
extern "C" long mktime(Date *);
int main() {
  Time a{}, b{}, r{};
  if (clock_gettime(0,&a) || clock_gettime(1,&b) || clock_getres(1,&r)) return 1;
  if (clock_gettime(6,&r) != -1 || clock_getres(-1,&r) != -1) return 2;
  Date d{};
  long n = -1;
  if (!localtime_r(&n,&d) || d.year != 69 || d.hour != 23 || d.offset != 0 ||
      d.zone[0] != 'U' || mktime(&d) != -1) return 3;
  d.sec += 2;
  if (mktime(&d) != 1 || d.year != 70 || d.sec != 1) return 4;
  char c = 7;
  if (getentropy(&c,1) == -1)
    return a.sec || a.ns || b.sec || b.ns || r.ns != 1 || c != 7 ? 5 : 0;
  return b.sec == 30 && r.ns == 100 ? int(a.sec) + c : 6;
}
)"}});
  auto compiled =
      require_input(engine.compile({project, {"services.cpp"}}, Product::IR));
  expect(compiled.module.has_value(), "service test compilation failed");
  FixtureServices fixture;
  for (bool custom : {false, true, false}) {
    RunOptions options;
    if (custom)
      options.services = fixture;
    auto run = require_input(engine.execute(*compiled.module, options));
    expect(run.value == (custom ? 42 : 0), "guest service state leaked");
  }
}

void observe_source(const Engine &engine) {
  string original = "\xef\xbb\xbf#define BAD )\r\n#line 80 \"generated\"\r\n/* "
                    "🐈 */ int x = BAD;\r\n";
  MemoryProject files({{"main.cpp", original}});
  SourceMap sites;
  CompileRequest request{files, {"main.cpp"}};
  request.sites = &sites;
  auto result = require_input(engine.check(request));
  expect(bool(result.rejection), "missing source rejection");
  auto diagnostic = result.rejection->json();
  sites.annotate(diagnostic);
  auto &loc = diagnostic.at("location");
  auto &span = loc.at("span");
  expect(loc.at("file").str() == "generated" &&
             loc.at("line").integer() == 80 &&
             span.at("file").str() == "main.cpp" &&
             span.at("begin").number() == int64_t(original.rfind("BAD")) &&
             span.at("end").number() == int64_t(original.rfind("BAD") + 3) &&
             span.at("utf16").at("start").at("line").integer() == 2 &&
             span.at("utf16").at("start").at("character").integer() == 17 &&
             loc.at("macro_spellings").array().front().at("begin").number() ==
                 int64_t(original.find(')')),
         "macro source coordinates changed");
}

void cancel_stages(const Engine &engine) {
  MemoryProject files({{"job.cpp", R"(
constexpr int f(int n) { int r=0; while(n) r+=n--; return r; }
static_assert(f(5)==15);
int main(){return f(5);}
)"}});
  for (string stage : {"preprocess", "parse", "constexpr", "lower", "vm"}) {
    CancelCheck stop = [&](string_view where) { return where == stage; };
    CompileRequest r{files, {"job.cpp"}};
    r.cancel = &stop;
    auto cancelled = engine.run(r);
    expect(!cancelled && cancelled.error().code == "E.cancelled" &&
               cancelled.error().what() == stage,
           "request did not stop at the selected stage");
    r.cancel = nullptr;
    auto next = require_input(engine.run(r));
    expect(next.execution && next.execution->value == 15,
           "cancel leaked to next run");
  }
}

RunReport valid(const Engine &engine) {
  MemoryProject project(
      {{"src/main.cpp", R"(
#include "value.h"
#include "./value.h"
#if __has_include("stale.h") || defined(STALE) || __has_include("/etc/hosts")
#error unexpected input
#endif
extern "C" int putchar(int);
extern "C" int getchar();
int count;
static_assert(__DATE__[0] == 'J' && __TIME__[0] == '0');
int main(){ putchar(getchar()); return value + ++count; }
)"},
       {"src/value.h", "#pragma once\nconstexpr int value = 41;"}});
  CompileRequest request{project, {"src/main.cpp"}};
  auto checked = require_input(engine.check(request));
  expect(!checked.rejection && checked.warnings.empty(), "check failed");
  RunOptions opts;
  opts.input = string(1, '\0');
  return require_input(engine.run(request, opts));
}
} // namespace

int main() {
  using namespace cf;
  Engine engine;
  proposal_selection();
  fixed_calendar();
  guest_services(engine);
  observe_source(engine);
  cancel_stages(engine);
  auto first = valid(engine);
  MemoryProject invalid(
      {{"src/main.cpp", "#include \"stale.h\"\n"},
       {"src/stale.h", "#warning hi\n#define STALE 1\nint x = ;"}});
  CompileRequest broken{invalid, {"src/main.cpp"}};
  auto bad = require_input(engine.run(broken));
  expect(!bad.execution && bad.rejection &&
             bad.rejection->loc.file == "src/stale.h" &&
             bad.rejection->loc.line == 3 && bad.warnings.size() == 1,
         "source diagnostic or warning lost");
  MemoryProject infinite({{"main.cpp", "int main(){for (;;){} }"}});
  RunOptions limit;
  limit.steps = 32;
  auto stopped = require_input(engine.run({infinite, {"main.cpp"}}, limit));
  expect(stopped.execution && stopped.execution->trap &&
             stopped.execution->trap->code == "E.vm.limit" &&
             !stopped.execution->value,
         "lost VM trap");
  auto last = valid(engine);
  for (auto run : {&first, &last}) {
    expect(!run->rejection && run->warnings.empty() && run->execution &&
               run->execution->value == 42 &&
               run->execution->output == string(1, '\0') &&
               run->execution->errors.empty(),
           "request data leaked");
  }
  expect(first.execution->steps == last.execution->steps,
         "unexpected VM state");

  for (const char *path :
       {"../leak", "root/../../leak", "/main.cpp", "./main.cpp"}) {
    try {
      MemoryProject invalid_path(
          {{"main.cpp", ""}, {path, "duplicate or invalid"}});
      expect(false, "bad project path accepted");
    } catch (const Error &e) {
      expect(e.code == "E.project.path", "wrong project path diagnostic");
    }
  }
  MemoryProject isolated({{"main.cpp", "#include \"README.md\"\n"}});
  auto missing = require_input(engine.check({isolated, {"main.cpp"}}));
  expect(missing.rejection && missing.rejection->code == "E.cpp",
         "ambient file lookup");
  expect(!isolated.contains("/main.cpp") && !isolated.contains("../main.cpp") &&
             !isolated.read("main.cpp", 1000),
         "invalid project read");
  MemoryProject range({{"test.cpp", R"(
int d=0; struct G { ~G(){ ++d; } };
int main(){ int a[]{42}; for(auto x : (G{},a)) return d; return 2; }
)"}});
  LifetimeTrace trace(2);
  CompileRequest traced{range, {"test.cpp"}};
  traced.lifetime = &trace;
  for (int year : {20, 23}) {
    traced.dialect.year = year;
    auto run = require_input(engine.run(traced));
    using enum LifetimeTrace::Kind;
    expect(run.execution && run.execution->value == (year == 20 ? 1 : 0) &&
               trace.truncated() && trace.events().size() == 2 &&
               trace.events()[1].kind == (year == 20 ? End : ReturnRead),
           "trace overflow changed result or leaked events");
  }
  auto foreign = CompileRequest{isolated, {"main.cpp"}};
  foreign.target = {Target::ARM64, Target::Darwin};
  expect(!engine.run(foreign), "native target accepted as checked VM");
}
