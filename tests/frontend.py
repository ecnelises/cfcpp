import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest
from unittest.mock import patch

from backend import TARGETS, host_target, linker_for, runs_natively
from conformance.runner.links import denied_links, link_defines

ROOT = Path(__file__).resolve().parents[1]


def suite(tool):
    class Source(unittest.TestCase):
        def test_builtin_symbols(self):
            source = """#include <stdfloat>
void tag(float) {}
void tag(double) {}
void tag(long double) {}
void tag(std::float32_t) {}
void tag(std::float64_t) {}
void tag(decltype(nullptr)) {}
"""
            expected = {"_Z3tag" + code for code in ("f", "d", "e", "DF32_", "DF64_", "Dn")}
            for year in (23, 26):
                tree = json.loads(tool("", f"-std=c++{year}", "--emit-ast", "-", input=source))
                self.assertEqual({f["symbol"] for f in tree["functions"] if f["name"] == "tag"},
                                 expected)

        def test_contract_modes(self):
            source = """#include <contracts>
using namespace std::contracts;
int visits;
bool test() { ++visits; return false; }
void handle_contract_violation(const contract_violation& v) {
  if (v.is_terminating()) throw 1;
  if (v.semantic() == evaluation_semantic::observe &&
      v.kind() == assertion_kind::assert) {
    invoke_default_contract_violation_handler(v);
    ++visits;
  }
}
#line 91 "site.cpp"
int main() {
  for (int i = 0; i != 21; ++i) contract_assert(test());
  return visits;
}"""
            for opt in ("-O0", "-O2"):
                flags = ["--run", "--json", "-std=c++26", opt]
                with self.subTest(opt=opt):
                    result = json.loads(tool("", *flags, "-fcontracts=observe", "-", input=source))
                    self.assertEqual(result["result"], 42)
                    messages = result["stderr"].splitlines()
                    self.assertEqual(len(messages), 16)
                    self.assertTrue(all("site.cpp:92:" in line and "assertion failed in main: test()"
                                        in line for line in messages))
                    ignored = json.loads(tool("", *flags, "-fcontracts=ignore", "-", input=source))
                    self.assertEqual((ignored["result"], ignored["stderr"]), (0, ""))
                    quick = json.loads(tool("", *flags, "-fcontracts=quick-enforce", "-",
                                            input=source, ok=False))
                    self.assertEqual((quick["code"], quick["location"]["line"]), ("E.vm.contract", 92))
                    enforced = json.loads(tool("", *flags, "-fcontracts=enforce", "-",
                                               input=source, ok=False))
                    self.assertEqual(enforced["code"], "E.vm.terminate")
            self.assertIn("unknown contract evaluation semantic",
                          tool("", "-fcontracts=invalid", "-", input=source, ok=False))
            bad = "void f(int i) { contract_assert(++i); }"
            diag = json.loads(tool("check", "-std=c++26", "-fcontracts=ignore",
                                   "--json", "-", input=bad, ok=False))
            self.assertEqual(diag["code"], "E.type.modify")
            test = "constexpr int f() pre(false) { return 42; } static_assert(f() == 42);"
            tool("check", "-std=c++26", "-fcontracts=ignore", "-", input=test)
            for mode in ("observe", "quick-enforce", "enforce"):
                diag = json.loads(tool("check", "-std=c++26", f"-fcontracts={mode}",
                                       "--json", "-", input=test, ok=False))
                self.assertEqual(diag["code"], "E.constexpr")

        def test_declaration_attributes(self):
            code = """struct S { [[no_unique_address]] int a, b; int c [[no_unique_address]], d; };
[[noreturn]] void f();
void f() { throw 1; }
int f(int x) { return x; }
[[vendor::noreturn]] void g() {}
"""
            tree = json.loads(tool("", "--emit-ast", "-", input=code))
            fields = next(r for r in tree["records"] if r["name"] == "S")["fields"]
            self.assertEqual([f["name"] for f in fields if f.get("no_unique_address")],
                             ["a", "b", "c"])
            self.assertEqual([(f["name"], len(f["params"])) for f in tree["functions"]
                              if f.get("noreturn")], [("f", 0)])

        def test_contract_ast(self):
            code = "int f(int i) pre(i >= 0) post(r: r > 0) { contract_assert(i < 20); return i+1; }"
            tree = json.loads(tool("", "-std=c++26", "--emit-ast", "-", input=code))
            fn = next(f for f in tree["functions"] if f["name"] == "f")
            self.assertEqual([c["assertion"] for c in fn["contracts"]], ["pre", "post"])
            self.assertEqual(fn["contracts"][1]["variable"]["name"], "r")
            self.assertEqual(fn["body"]["children"][0]["assertion"], "assert")
            hidden = "#include <contracts>\nauto handler = &handle_contract_violation;"
            diag = json.loads(tool("check", "-std=c++26", "--json", "-", input=hidden, ok=False))
            self.assertEqual(diag["code"], "E.lookup.name")

        def test_contract_replacement(self):
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                site = root / "site.cpp"
                handler = root / "handler.cpp"
                site.write_text("""int f(int n) pre(n > 0) { return 0; }
int main() { try { return f(-1); } catch(int n) { return n; } }""")
                handler.write_text("""#include <contracts>
void handle_contract_violation(const std::contracts::contract_violation& v) {
  if (v.is_terminating() && v.kind() == std::contracts::assertion_kind::pre)
    throw 42;
  throw 1;
}""")
                for opt in ("-O0", "-O2"):
                    flags = ["-std=c++26", opt]
                    result = json.loads(tool("", *flags, "--run", "--json", site, handler))
                    self.assertEqual(result["result"], 42)
                    for src in (site, handler):
                        tool("", *flags, "-c", src, "-o", src.with_suffix(".o"))
                    exe = root / "app"
                    for first, last in ((site, handler), (handler, site)):
                        tool("", first.with_suffix(".o"), last.with_suffix(".o"), "-o", exe)
                        result = subprocess.run([exe], cwd=tmp, timeout=5, capture_output=True)
                        self.assertEqual((result.returncode, result.stderr), (42, b""))

        def test_literal_limits(self):
            source = r'''#if !__has_cpp_attribute(cfcpp :: literal_max)
#error missing attribute
#endif
constexpr int operator""_m(unsigned long long)
    [[using cfcpp: literal_max(6 * 7)]];
constexpr int operator""_m(unsigned long long n) { return int(n); }
constexpr int operator""_m(long double) { return 9; }
static_assert(42_m == 42 && 50.0_m == 9);
int main() { return operator""_m(43ULL) - 1; }
'''
            failures = (
                (source + 'auto v = 43_m;', "E.literal.range"),
                (source + 'using T = decltype(0x2b_m);', "E.literal.range"),
                (source + 'constexpr int operator""_m(unsigned long long) '
                 '[[cfcpp::literal_max(10)]];', "E.literal.limit"),
                ('void f(unsigned long long) [[cfcpp::literal_max(42)]];', "E.literal.limit"),
                ('int operator""_b(long double) [[cfcpp::literal_max(42)]];', "E.literal.limit"),
                ('int operator""_b(unsigned long long) [[cfcpp::literal_max(-1)]];', "E.literal.limit"),
                ('int operator""_b(unsigned long long) [[cfcpp::literal_max(1.0)]];', "E.literal.limit"),
            )
            with tempfile.TemporaryDirectory() as tmp:
                src = Path(tmp) / "literal.cpp"
                src.write_text(source)
                result = json.loads(tool("", "--run", "--json", src))
                self.assertEqual(result["result"], 42)
                for body, code in failures:
                    with self.subTest(body=body):
                        src.write_text(body)
                        diag = json.loads(tool("check", "--json", src, ok=False))
                        self.assertEqual(diag["code"], code)

        def test_recursive_satisfaction(self):
            source = """template<class D> struct B {
  int f() requires requires(D d) { d.f(); } { return 42; }
};
struct W : B<W> {};
int main() { W w; return w.f(); }
"""
            with tempfile.TemporaryDirectory() as tmp:
                src = Path(tmp) / "recursive.cpp"
                src.write_text(source)
                for year in (20, 23, 26):
                    diag = json.loads(tool("check", f"-std=c++{year}", "--json", src, ok=False))
                    self.assertEqual(diag["code"], "E.constraint.recursive")
                    self.assertEqual(diag["location"]["line"], 2)
            for case, names in (("concept", ["inspect<X>", "Available<X>"]),
                                ("head", ["f<X>"]), ("trailing", ["f<X>"])):
                src = ROOT / f"tests/conformance/cases/diagnostics/constraint-recursive-{case}.cpp"
                diag = json.loads(tool("check", "--json", src, ok=False))
                self.assertEqual([n["message"] for n in diag["notes"]],
                                 [f"while checking constraints of '{n}'" for n in names])

        def test_class_instantiation_depth(self):
            # A fresh parser used to look up a member type must share the
            # limit of the instantiation that requested the lookup.
            examples = {
                "friend": ("class Grant { template<class U> friend struct F; };\n"
                           "template<class T> struct F { using X = T;\n"
                           "  typename F<T*>::X f(typename F<T*>::X a) { return a; }\n"
                           "};\nint n = sizeof(F<int>);", 3),
                "alias": ("template<int N> struct F {\n"
                          "  using X = typename F<N + 1>::X;\n"
                          "};\nint n = sizeof(F<0>);", 2),
                "nested": ("template<int N> struct F { struct Inner {\n"
                           "  using X = typename F<N + 1>::Inner::X;\n"
                           "}; };\nint n = sizeof(F<0>::Inner);", 2),
                "field": ("template<int N> struct F {\n"
                          "  F<N + 1> member;\n"
                          "};\nint n = sizeof(F<0>);", 2),
            }
            for year in (20, 23, 26):
                for case, (source, line) in examples.items():
                    with self.subTest(year=year, case=case):
                        error = json.loads(tool("check", f"-std=c++{year}", "--json", "-",
                                                input=source, ok=False))
                        self.assertEqual(error["code"], "E.template")
                        self.assertIn("instantiation depth exceeded", error["message"])
                        self.assertEqual(error["location"]["line"], line)
                        self.assertTrue(error["notes"])

        def test_primary_template_query(self):
            source = """template<class T> struct A {
  using member = typename T::member;
};
template<class T> struct A<T*> { int value; };
template<> struct A<long> {};
template<class T> requires (sizeof(T) == 2) struct A<T> {};
struct X { using member = int; };
using Y = A<X>;
static_assert(__builtin_cfcpp_trait(is_from_primary, A<int>));
static_assert(__builtin_cfcpp_trait(is_from_primary, const Y));
static_assert(!__builtin_cfcpp_trait(is_from_primary, A<long>));
static_assert(!__builtin_cfcpp_trait(is_from_primary, A<int*>));
static_assert(!__builtin_cfcpp_trait(is_from_primary, A<short>));
static_assert(!__builtin_cfcpp_trait(is_from_primary, X));
static_assert(sizeof(Y) && sizeof(A<int*>) && sizeof(A<long>));
static_assert(__builtin_cfcpp_trait(is_from_primary, Y));
static_assert(!__builtin_cfcpp_trait(is_from_primary, A<int*>));
static_assert(!__builtin_cfcpp_trait(is_from_primary, A<long>));
int main() { return 42; }
"""
            with tempfile.TemporaryDirectory() as tmp:
                src = Path(tmp) / "primary.cpp"
                src.write_text(source)
                self.assertEqual(json.loads(tool("", "--run", "--json", src))["result"], 42)

        def test_source_location_policy(self):
            source = r"""#include <source_location>
#include <cstdio>
using L = std::source_location;
void report(L value = L::current()) {
  std::printf("%s %u %u %s\n", value.file_name(), value.line(), value.column(), value.function_name());
}
namespace example {
struct Site {
  static void record() {
#line 720 "reported.cc"
    report();
    report(L::current());
  }
};
}
int main() { example::Site::record(); }
"""
            with tempfile.TemporaryDirectory() as tmp:
                src = Path(tmp) / "site.cpp"
                src.write_text(source)
                for year in (20, 23, 26):
                    with self.subTest(year=year):
                        result = json.loads(tool("", "--run", "--json", f"-std=c++{year}", src))
                        self.assertEqual(result["result"], 0)
                        self.assertEqual(result["stdout"],
                                         "reported.cc 720 11 record\nreported.cc 721 22 record\n")
                src.write_text("consteval int f() noexcept = __builtin_cfcpp_source_location;\n")
                error = json.loads(tool("check", "--json", src, ok=False))
                self.assertEqual(error["code"], "E.builtin.signature")

        def check_native_model(self, name, year, expected, *flags):
            src = ROOT / f"tests/programs/{name}.cpp"
            with tempfile.TemporaryDirectory() as tmp:
                exe = Path(tmp) / name
                for opt in ("-O0", "-O2"):
                    with self.subTest(opt=opt):
                        tool("", f"-std=c++{year}", opt, *flags, src, "-o", exe)
                        result = subprocess.run([exe], cwd=tmp, timeout=30, capture_output=True, text=True)
                        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
                        self.assertEqual((result.stdout, result.stderr), (expected, ""))

        def test_multibyte(self):
            self.check_native_model("multibyte", 20, "1112064 Unicode scalars\n")

        def test_wide_numbers(self):
            self.check_native_model("wide_numbers", 20, "8192 wide number conversions\n")

        def test_text_encoding(self):
            self.check_native_model("text_encoding", 26, "256 registered encodings and 882 names\n")
            for all_, ctype, lang, name in [
                ("C", "C.UTF-8", "C.UTF-8", "US-ASCII"),
                ("", "de_DE.utf8", "C", "UTF-8"),
                ("", "", "en_US.UTF-8@variant", "UTF-8"),
                ("", "", "C", "US-ASCII"),
            ]:
                with self.subTest(all=all_, ctype=ctype, lang=lang), \
                        patch.dict(os.environ, LC_ALL=all_, LC_CTYPE=ctype, LANG=lang):
                    self.check_native_model("encoding_environment", 26, name + "\n")

        def test_searchers(self):
            self.check_native_model("searchers", 20, "64897 pairs\n")

        def test_calendar_cycles(self):
            self.check_native_model("calendar_cycles", 20, "292194 calendar days\n")

        def test_chrono_durations(self):
            self.check_native_model("chrono_durations", 20, "65536 tick conversions\n")

        def test_leap_cycles(self):
            self.check_native_model("leap_cycles", 20, "248913 leap second samples\n")

        def test_current_zone(self):
            src = ROOT / "tests/programs/current_zone.cpp"
            for tz, expected in (("US/Eastern", "America/New_York"),
                                 (":/usr/share/zoneinfo/Asia/Katmandu", "Asia/Kathmandu"),
                                 ("UTC0", "Etc/UTC")):
                with self.subTest(tz=tz), patch.dict(os.environ, TZ=tz):
                    self.check_native_model("current_zone", 20, expected + "\n")
                    result = json.loads(tool("", "--run", "--json", "-std=c++20", src))
                    self.assertEqual((result["result"], result["stdout"]), (0, expected + "\n"))

        def test_local_time(self):
            expected = ("2024-03-10 01:59:59 PST -0800\n"
                        "2024-03-10 03:00:00 PDT -0700\n"
                        "2024-11-03 01:30:00 PDT -0700\n"
                        "2024-11-03 01:30:00 PST -0800\n")
            src = ROOT / "tests/programs/local_time.cpp"
            with patch.dict(os.environ, TZ="PST8PDT,M3.2.0,M11.1.0"):
                self.check_native_model("local_time", 26, expected)
                for opt in ("-O0", "-O2"):
                    result = json.loads(tool("", "--run", "--json", "-std=c++26", opt, src))
                    self.assertEqual((result["result"], result["stdout"]), (0, expected))
            for call in ("clock_gettime", "clock_getres"):
                bad = (f'extern "C" int {call}(int, void *);\n'
                       f'int main() {{ char c; return {call}(0, &c); }}')
                diag = json.loads(tool("", "--run", "--json", "-", input=bad, ok=False))
                self.assertEqual(diag["code"], "E.vm.ub.bounds")

        def test_bit_counts(self):
            for year in (20, 26):
                for flags in ((), ("-D__CFCPP_PORTABLE_BIT_COUNTS=1",)):
                    with self.subTest(year=year, flags=flags):
                        self.check_native_model("bit_counts", year, "196864 bit count inputs\n", *flags)

        def test_packed_bits(self):
            self.check_native_model("packed_bits", 20, "16384 transitions\n")

        def test_raw_storage(self):
            for year in (20, 26):
                with self.subTest(year=year):
                    self.check_native_model("raw_storage", year, "1290 construction trials\n")

        def test_fenv_effects(self):
            src = ROOT / "tests/programs/fenv_effects.cpp"
            with tempfile.TemporaryDirectory() as tmp:
                exe = Path(tmp) / "fenv"
                for opt in ("-O0", "-O2"):
                    with self.subTest(opt=opt):
                        result = json.loads(tool("", opt, "--run", "--json", src))
                        self.assertEqual(result["result"], 42)
                        tool("", opt, src, "-o", exe)
                        run = subprocess.run([exe], cwd=tmp, timeout=30, capture_output=True)
                        self.assertEqual(run.returncode, 42, run.stderr)

        def test_filesystem_tree(self):
            flags = link_defines(denied_links()) if os.name == "nt" else []
            self.check_native_model("filesystem_tree", 20,
                                    "1024 binary copies and 128 directory levels\n", *flags)

        def test_regex_limits(self):
            self.check_native_model("regex_limits", 20, "1048577 characters and two resource limits\n")

        def test_range_sequences(self):
            self.check_native_model("range_sequences", 23, "43720 pairs\n")

        def test_segmented_deque(self):
            self.check_native_model("segmented_deque", 20, "24576 deque edits\n")

        def test_linked_sequences(self):
            self.check_native_model("linked_sequences", 20, "16384 linked sequence edits\n")

        def test_red_black_invariants(self):
            self.check_native_model("rb_invariants", 20,
                                    "14400 order pairs and 65536 red-black edits\n")

        def test_valarray_selections(self):
            self.check_native_model("valarray_selections", 20, "2048 array selections\n")

        def test_simd_lanes(self):
            self.check_native_model("simd_lanes", 26, "9216 SIMD lane selections\n")

        def test_simd_math(self):
            self.check_native_model("simd_math", 26, "116 SIMD math calls\n")

        def test_reflection_traits(self):
            self.check_native_model("reflection_traits", 26, "114 reflection traits\n")

        def test_linalg_products(self):
            self.check_native_model("linalg_products", 26, "9216 matrix systems\n")

        def test_mdspan_slices(self):
            self.check_native_model("mdspan_slices", 26, "5120 multidimensional selections\n")

        def test_random_device(self):
            source = r"""#include <random>
#include <stdexcept>
#include <string>
int main() {
  std::random_device first("default");
  std::random_device second("");
  first();
  second();
  try {
    std::random_device bad(std::string("default\0tail", 12));
    return 1;
  } catch (const std::runtime_error &e) {
    if (!*e.what()) return 2;
  }
  return 42;
}
"""
            for opt in ("-O0", "-O2"):
                with self.subTest(opt=opt):
                    result = json.loads(tool("", "--run", "--json", opt, "-", input=source))
                    self.assertEqual(result["result"], 42)
            overflow = """extern "C" int getentropy(void *, unsigned long);
int main() {
  char x;
  if (getentropy(&x, 257) != -1)
    return 1;
  return getentropy(&x, 2);
}
"""
            result = json.loads(tool("", "--run", "--json", "-", input=overflow, ok=False))
            self.assertEqual(result["code"], "E.vm.ub.bounds")
            self.assertEqual(result["location"]["line"], 6)

        def test_random_moments(self):
            for year in (20, 26):
                with self.subTest(year=year):
                    self.check_native_model("random_moments", year,
                                            "23 distribution checks with 16384 samples each\n")

        def test_random_engines(self):
            self.check_native_model("random_engines", 20,
                                    "10000 outputs from each of 9 engines\n")

        def test_hash_invariants(self):
            self.check_native_model("hash_invariants", 20, "65536 hash chain edits\n")

        def test_ordered_sequences(self):
            self.check_native_model("ordered_sequences", 20, "32768 ordered container edits\n")

        def test_hive_edits(self):
            self.check_native_model("hive_edits", 26,
                                    "32768 hive edits and 8192 sparse slots\n")

        def test_flat_containers(self):
            self.check_native_model("flat_containers", 23,
                                    "32768 flat container edits and 4096 searches\n")

        def test_ordered_complexity(self):
            self.check_native_model("ordered_complexity", 20,
                                    "4096 sorted inputs and 8192 bound queries\n")

        def test_container_adaptors(self):
            self.check_native_model("container_adaptors", 20, "16384 adaptor transitions\n")

        def test_saturation(self):
            self.check_native_model("saturation", 26, "131072 saturation pairs\n")

        def test_order_statistics(self):
            self.check_native_model("order_statistics", 20, "41280 selections\n")

        def test_vm_arguments_and_limits(self):
            source = r"""
#include <cstdio>
int main(int argc, char* argv[]) {
    if (argc != 4 || argv[4] != nullptr) return 1;
    argv[1][0] = 'H';
    std::printf("%s:%s%s:%s:%c", argv[0], argv[1], argv[2], argv[3], std::getchar());
    return std::getchar() == EOF ? 42 : 1;
}"""
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                src, exe, data = root / "args.cpp", root / "args.cfvm", root / "input"
                src.write_text(source)
                data.write_text("!")
                args = ["--argv0=prog", "--", "hi", " with space", "--json"]
                first = json.loads(tool("", "--run", "--json", "--input=!", src, *args))
                self.assertEqual(first["stdout"], "prog:Hi with space:--json:!")
                self.assertEqual(first["stderr"], "")
                self.assertEqual(first["result"], 42)
                tool("", "--target=vm", src, "-o", exe)
                second = json.loads(tool("vm", "--stdin=" + str(data), exe, *args))
                self.assertEqual(first, second)
                for flag in ("--steps=1", "--memory=1", "--depth=1"):
                    err = json.loads(tool("vm", "--json", flag, exe, *args, ok=False))
                    self.assertEqual(err["code"], "E.vm.limit", flag)
                err = json.loads(tool("", "--run", "--json", "--input=x", "--stdin=-",
                                      src, ok=False))
                self.assertEqual(err["code"], "E.driver")

        def test_recursive_generator_example(self):
            src = ROOT / "examples/generator.cpp"
            expected = "7\n9\n11\n19\n"
            with tempfile.TemporaryDirectory() as tmp:
                exe = Path(tmp) / "traverse"
                for opt in ("-O0", "-O2"):
                    result = json.loads(tool("", "--run", "--json", opt, "-std=c++26", src))
                    self.assertEqual((result["result"], result["stdout"], result["stderr"]),
                                     (0, expected, ""))
                    tool("", "-std=c++23", opt, src, "-o", exe)
                    native = subprocess.run([exe], capture_output=True, text=True, timeout=10)
                    self.assertEqual((native.returncode, native.stdout, native.stderr),
                                     (0, expected, ""))

        def test_coroutine_transfer(self):
            src = ROOT / "tests/conformance/cases/language/coroutine-transfer-chain.cpp"
            ast = json.loads(tool("", "--emit-ast", "--target=vm", src))
            function, = [f for f in ast["functions"] if f.get("coroutine")]
            self.assertEqual(function["name"], "link")
            self.assertEqual(function["coroutine"]["promise"], "Task::promise_type")
            self.assertEqual(function["body"]["kind"], "coroutine")
            raw = tool("fe", "--target=vm", src)
            for opt in ("-O0", "-O2"):
                ir = tool("opt", opt, "-", input=raw)
                self.assertTrue(json.loads(tool("opt", "--verify", "-", input=ir))["valid"])
                # 640 transfers must fit in a small budget of nested calls.
                result = json.loads(tool("vm", "--json", "--depth=18", "-", input=ir))
                self.assertEqual(result["result"], 42)
                self.assertEqual((result["stdout"], result["stderr"]), ("", ""))

        def test_vm_files(self):
            source = r"""
#include <cerrno>
#include <cstdio>
#include <cstring>
extern "C" int mkdir(const char *, unsigned);
int main(int argc, char **argv) {
  if (argc != 3 || std::fopen(argv[1], "wb") || errno != ENOENT)
    return 7;
  if (mkdir(argv[2], 0700) || std::fopen(argv[1], "rb") || errno != ENOENT)
    return 1;
  std::perror("open");
  auto f = std::fopen(argv[1], "w+b");
  if (!f || std::ungetc('+', stdin) != '+')
    return 2;
  int x = 0;
  if (std::scanf("%d", &x) != 1 || std::getchar() != ':' || x != 42)
    return 3;
  int count = -1;
  if (std::fprintf(f, "%#x%n", unsigned(x), &count) != 4 || count != 4)
    return 4;
  std::rewind(f);
  if (std::ungetc('!', f) == EOF || std::getc(f) != '!' || std::ftell(f) != 0)
    return 5;
  char b[8]{};
  if (!std::fgets(b, sizeof(b), f) || std::strcmp(b, "0x2a"))
    return 6;
  if (std::fclose(f) || std::remove(argv[1]))
    return 7;
  char temp[L_tmpnam]{};
  if (std::tmpnam(temp) != temp || !std::strcmp(temp, std::tmpnam(nullptr)))
    return 8;
  return x;
}
"""
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                src = root / "stream.cpp"
                path = root / "input.bin"
                path.write_bytes(b"host content")
                src.write_text(source)
                for opt in ("-O0", "-O2"):
                    # Use the same path relative to the host and guest working
                    # directories, including on hosts with drive letters.
                    args = ["--input=42:rest", "--", f"{root.name}/input.bin", root.name]
                    result = json.loads(tool("", "--run", "--json", opt, src,
                                             *args, cwd=root.parent))
                    self.assertEqual(result["result"], 42)
                    self.assertEqual(result["stdout"], "")
                    self.assertEqual(result["stderr"], "open: No such file or directory\n")
                    self.assertEqual(path.read_bytes(), b"host content")
                    tool("", "--target=vm", opt, src, "-o", root / "stream.vm")
                    saved = tool("vm", root / "stream.vm", *args, cwd=root.parent)
                    self.assertEqual(json.loads(saved), result)
                    self.assertEqual(path.read_bytes(), b"host content")

        def test_jump_storage(self):
            src = ROOT / "tests/programs/jump_storage.cpp"
            for opt in ("-O0", "-O2"):
                with self.subTest(opt=opt):
                    result = json.loads(tool("", "--run", "--json", "--memory=131072",
                                             opt, src))
                    self.assertEqual(result["result"], 42)
                    error = json.loads(tool("", "--run", "--json", "--memory=8192",
                                            opt, src, ok=False))
                    self.assertEqual(error["code"], "E.vm.limit")

        def test_vm_directories(self):
            src = ROOT / "tests/programs/vm_directories.cpp"
            for opt in ("-O0", "-O2"):
                result = json.loads(tool("", "--run", "--json", "--memory=131072", opt, src))
                self.assertEqual(result["result"], 42)
                result = json.loads(tool("", "--run", "--json", "--memory=65536", opt,
                                         src, ok=False))
                self.assertEqual(result["code"], "E.vm.limit")
                self.assertIn("filesystem storage", result["message"])

        def test_vm_stream_limits(self):
            source = r"""
#include <cstdio>
int main() {
  auto f = std::tmpfile();
  if (!f || std::fseek(f, 8192L, SEEK_SET))
    return 1;
  return std::fputc('!',f);
}"""
            result = json.loads(tool("", "--run", "--json", "--memory=4096", "-",
                                     input=source, ok=False))
            self.assertEqual(result["code"], "E.vm.limit")

        def test_vm_c23_formats(self):
            source = r"""
#include <cstdio>
int main() {
  unsigned x = 0;
  if (std::sscanf("0b101010", "%b", &x) != 1)
    return 1;
  std::printf("%#b %#B %#.0a", x, x, 1.0);
  return int(x);
}"""
            result = json.loads(tool("", "--run", "-std=c++26", "--json", "-", input=source))
            self.assertEqual(result["result"], 42)
            self.assertEqual(result["stdout"], "0b101010 0B101010 0x1.p+0")

        def test_local_class_redefinition(self):
            source = "struct Item {};\nint f() {\nstruct Item {};\nstruct Item {};\nreturn 0;\n}"
            error = json.loads(tool("check", "--json", "-", input=source, ok=False))
            self.assertEqual(error["location"]["line"], 4)
            self.assertEqual(error["message"], "redefinition of class 'Item'")

        def test_standard_workflows(self):
            # The filename starts with the first applicable edition. Keep
            # exercising older programs in every later language mode.
            samples = sorted((ROOT / "tests/programs/standards").glob("*.cpp"))
            self.assertTrue(samples)
            with tempfile.TemporaryDirectory() as tmp:
                program = Path(tmp) / "sample"
                for src in samples:
                    first = int(src.stem.split("-", 1)[0])
                    self.assertIn(first, (20, 23, 26))
                    for year in (20, 23, 26):
                        if year < first:
                            continue
                        with self.subTest(source=src.name, standard=year):
                            flags = (f"-std=c++{year}", "-O2", src)
                            vm = json.loads(tool("", "--run", "--json", *flags))
                            self.assertEqual((vm["result"], vm["stdout"], vm["stderr"]), (42, "", ""))
                            tool("", *flags, "-o", program)
                            native = subprocess.run([program], capture_output=True, text=True, timeout=10)
                            self.assertEqual((native.returncode, native.stdout, native.stderr), (42, "", ""))

        def test_end_to_end(self):
            samples = {
                "examples/sum.cpp": (45, ""), "examples/geometry.cpp": (42, "hello cfcpp\n"),
                "tests/programs/functions.cpp": (17, ""), "tests/programs/lifetime.cpp": (4, ""),
                "tests/programs/value.cpp": (37, ""),
                "tests/programs/lambda.cpp": (42, ""),
                "tests/programs/traits.cpp": (42, ""),
                "tests/programs/callback.cpp": (42, ""),
                "tests/programs/global.cpp": (42, "1234!dca"),
                "tests/programs/static.cpp": (42, ""),
                "tests/programs/temporaries.cpp": (0, ""),
                "tests/programs/vec.cpp": (42, ""),
                "tests/programs/shared_storage.cpp": (0, ""),
                "tests/programs/sort.cpp": (26, ""),
                "tests/programs/numeric.cpp": (29, ""),
                "tests/programs/hello.cpp": (0, "hello cfcpp, answer = 42 ff\n"),
                "tests/programs/view.cpp": (0, "world 3\n"),
                "tests/programs/strings.cpp": (0, "cfcpp! value = -42\n"),
                "tests/programs/stdio.cpp": (0, "'+0000042/0xff' -12 99 -1024 0.125 1e-08 %\n"),
            }
            with tempfile.TemporaryDirectory() as tmp:
                for file, (rc, stdout) in samples.items():
                    src = ROOT / file
                    for year in (20, 23, 26):
                        with self.subTest(source=file, standard=year):
                            result = json.loads(tool("", "--run", "--json", f"-std=c++{year}", src))
                            self.assertEqual(result["result"], rc)
                            self.assertEqual(result["stdout"], stdout)
                    for level in ("-O0", "-O2"):
                        with self.subTest(source=file, optimization=level):
                            raw = tool("fe", src)
                            optimized = tool("opt", level, input=raw)
                            result = json.loads(tool("vm", input=optimized))
                            self.assertEqual((result["result"], result["stdout"]), (rc, stdout))
                            exe = Path(tmp) / "program"
                            tool("", level, src, "-o", exe)
                            p = subprocess.run([exe], capture_output=True, text=True, timeout=3)
                            self.assertEqual((p.returncode, p.stdout), (rc, stdout))

        def test_library_feature_headers(self):
            # Include each header in isolation. A preceding <version> would
            # hide missing definitions in the feature's own headers.
            rows = (ROOT / "tests/library_features.tsv").read_text().splitlines()
            revisions = {}
            for row in rows:
                if not row or row.startswith("#"):
                    continue
                since, name, value, headers = row.split("\t")
                versions = revisions.setdefault("__cpp_lib_" + name, {})
                self.assertNotIn(int(since), versions, name)
                versions[int(since)] = (int(value), [] if headers == "-" else headers.split())
            for year in (20, 23, 26):
                checks = {"version": []}
                for macro, versions in revisions.items():
                    edition = max((y for y in versions if y <= year), default=None)
                    if edition is None:
                        checks["version"].append(f"#ifdef {macro}\n#error premature {macro}\n#endif")
                        continue
                    value, headers = versions[edition]
                    check = f"#if {macro} < {value}L\n#error missing or stale {macro}\n#endif"
                    for name in ("version", *headers):
                        checks.setdefault(name, []).append(check)
                for header, body in checks.items():
                    with self.subTest(year=year, header=header):
                        source = "\n".join([f"#include <{header}>", *body, ""])
                        tool("", "--target=vm", f"-std=c++{year}", "-E", "-", input=source)

        def test_hardened_preconditions(self):
            # The implementation chooses quick-enforce for the library.
            # Even an observing user contract must never reach this handler.
            source = """#include <array>
#include <contracts>
void handle_contract_violation(const std::contracts::contract_violation&) {
  throw 7;
}
int main() {
  std::array<int, 1> a{42};
#line 82 "bounds.cpp"
  return a[1];
}
"""
            for mode in ("ignore", "observe", "enforce", "quick-enforce"):
                for level in ("-O0", "-O2"):
                    with self.subTest(mode=mode, level=level):
                        result = json.loads(tool("", "--target=vm", "--run", "--json",
                                                 "-std=c++26", level, f"-fcontracts={mode}",
                                                 "-", input=source, ok=False))
                        self.assertEqual(result["code"], "E.vm.contract")
                        self.assertEqual(result["location"]["file"], "bounds.cpp")
                        self.assertEqual(result["location"]["line"], 82)
            native = json.loads(tool("fe", "--target=aarch64-darwin", "-std=c++26",
                                     "-fcontracts=ignore", "-", input=source))
            calls = {i["symbol"] for f in native["functions"] for i in f["code"]
                     if i["op"] == "call"}
            self.assertIn("abort", calls)
            self.assertNotIn("__cf_contract_dispatch", calls)

        def test_freestanding_library(self):
            source = ROOT / "tests/programs/freestanding.cpp"
            host = host_target(tool)
            with tempfile.TemporaryDirectory() as tmp:
                for year in (20, 23, 26):
                    flags = ("-ffreestanding", f"-std=c++{year}", "-O2", source)
                    with self.subTest(year=year, target="vm"):
                        report = tool("", "--target=vm", "--run", "--json", *flags)
                        self.assertEqual(json.loads(report)["result"], 42)
                    for target in TARGETS:
                        if not shutil.which(linker_for(target, host)):
                            continue
                        with self.subTest(year=year, target=target):
                            exe = Path(tmp) / target
                            tool("", "--target=" + target, *flags, "-o", exe)
                            if runs_natively(host, target):
                                self.assertEqual(subprocess.run([exe], timeout=5).returncode, 42)

        def test_freestanding_heap(self):
            with tempfile.TemporaryDirectory() as tmp:
                exe = Path(tmp) / "storage"
                for name in ("freestanding_heap", "class-new-replace-nothrow"):
                    src = ROOT / "tests/programs" / (name + ".cpp")
                    for opt in ("-O0", "-O2"):
                        with self.subTest(source=name, opt=opt):
                            tool("", "-ffreestanding", "-std=c++26", opt, src, "-o", exe)
                            self.assertEqual(subprocess.run([exe], timeout=5).returncode, 42)

        def test_source_cross(self):
            host = host_target(tool)
            with tempfile.TemporaryDirectory() as tmp:
                for target in TARGETS:
                    with self.subTest(target=target):
                        src = ROOT / "tests/programs/value.cpp"
                        exe = Path(tmp) / "program"
                        options = ["-O2", "--target=" + target, "-ffreestanding"]
                        tool("", *options, "-c", src, "-o", exe)
                        linker = linker_for(target, host)
                        if not shutil.which(linker):
                            self.skipTest(linker)
                        tool("", *options, src, "-o", exe)
                        if runs_natively(host, target) or target.endswith("linux"):
                            emu = "qemu-" + target.split("-")[0]
                            if not runs_natively(host, target) and not shutil.which(emu):
                                self.skipTest(emu)
                            cmd = [exe] if runs_natively(host, target) else [emu, exe]
                            self.assertEqual(subprocess.run(cmd, timeout=3).returncode, 37)
                        elif __import__("importlib.util").util.find_spec("unicorn"):
                            from emulate import execute
                            self.assertEqual(execute(exe, target), 37)

        def check_linux_atexit(self, root):
            main = root / "entry.cpp"
            main.write_text("""
extern "C" {
extern void *__dso_handle;
int atexit(void (*)());
int putchar(int);
}
void early() { putchar('A'); }
void late() { putchar('B'); }
int main() {
  if (atexit(early) || atexit(late)) return 1;
  return __dso_handle ? *static_cast<int *>(__dso_handle) : 42;
}
""", encoding="utf-8")
            crt = root / "crt.cpp"
            crt.write_text("""
int marker = 43;
extern "C" { void *__dso_handle = &marker; }
""", encoding="utf-8")
            exe, entry, override = root / "exe", root / "entry.o", root / "crt.o"
            tool("", "-c", crt, "-o", override)
            for opt in ("-O0", "-O2"):
                tool("", opt, "-c", main, "-o", entry)
                for inputs, status in (((main,), 42), ((entry,), 42), ((entry, override), 43)):
                    with self.subTest(opt=opt, inputs=inputs):
                        tool("", opt, *inputs, "-o", exe)
                        p = subprocess.run([exe], capture_output=True, timeout=5)
                        self.assertEqual((p.returncode, p.stdout, p.stderr), (status, b"BA", b""))

        def test_cross_startup(self):
            host = host_target(tool)
            with tempfile.TemporaryDirectory() as tmp:
                if host.endswith("-linux"):
                    self.check_linux_atexit(Path(tmp))
                for target in TARGETS:
                    with self.subTest(target=target):
                        linker = linker_for(target, host)
                        if not shutil.which(linker):
                            continue
                        exe = Path(tmp) / "startup"
                        tool("", "-ffreestanding", "-O2", "--target=" + target,
                             ROOT / "tests/programs/startup.cpp", "-o", exe)
                        if runs_natively(host, target) or target.endswith("linux"):
                            emu = "qemu-" + target.split("-")[0]
                            if not runs_natively(host, target) and not shutil.which(emu):
                                continue
                            cmd = [exe] if runs_natively(host, target) else [emu, exe]
                            self.assertEqual(subprocess.run(cmd, timeout=3).returncode, 42)
                        elif __import__("importlib.util").util.find_spec("unicorn"):
                            from emulate import execute
                            self.assertEqual(execute(exe, target), 42)

        def test_delayed_member_lookup(self):
            # Compiler policy only. Changing lookup between the point of
            # declaration and complete class scope can be IFNDR. Never run
            # these sources or use an external compiler as a required oracle.
            late_names = {
                "call": ("get()", "static int get() { return 1; }"),
                "data": ("n", "inline static T n = 1;"),
            }
            for year in (20, 23, 26):
                option = f"-std=c++{year}"
                for label, (use, declaration) in late_names.items():
                    with self.subTest(year=year, kind=label):
                        source = ("template<class T> struct X {\n"
                                  f"  inline static T value = {use};\n"
                                  f"  {declaration}\n"
                                  "};\nint get_value() { return X<int>::value; }\n")
                        diag = json.loads(tool("check", option, "--json", "-",
                                               input=source, ok=False))
                        self.assertEqual(diag["code"], "E.lookup.name")
                        self.assertEqual(diag["location"]["line"], 2)
                for definition in ("int X<T>::f() { return 0; }", "int X<T>::n = 0;"):
                    with self.subTest(year=year, definition=definition):
                        source = ("template<class T> struct X {};\n"
                                  "template<class T> " + definition + "\n")
                        diag = json.loads(tool("check", option, "--json", "-",
                                               input=source, ok=False))
                        self.assertEqual(diag["code"], "E.member.definition")
                        self.assertEqual(diag["location"]["line"], 2)
                source = """constexpr int f() { return 42; }
template<class T> struct X {
  static constexpr T a = f();
  static constexpr int f() { return 1; }
};
static_assert(X<int>::a == 42);
template<class T> struct Y {
  static constexpr int f(long) { return 42; }
  static constexpr T a = f(0);
  static constexpr int f(int) { return 1; }
};
static_assert(Y<int>::a == 42);
"""
                tool("check", option, "--json", "-", input=source)

        def test_static_initialization_traps(self):
            src = "int f(){ static int n=f(); return n; } int main(){return f();}"
            diag = json.loads(tool("", "--run", "--json", "-", input=src, ok=False))
            self.assertEqual(diag["code"], "E.vm.ub.recursive-init")
            src = ("struct Pair {int x;int y;}; constexpr Pair p{1,2};"
                   "constexpr const int* first=&p.x; int main(){return first[1];}")
            diag = json.loads(tool("", "--run", "--json", "-", input=src, ok=False))
            self.assertEqual(diag["code"], "E.vm.ub.bounds")

        def test_multiple_units(self):
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                first = root / "first.cpp"
                last = root / "last.cpp"
                exe = root / "app"
                common = '#include <string_view>\ninline int add(int n){return n+1;}\n'
                first.write_text(common + 'static int x = 4; constexpr std::string_view v="first";'
                                 'int f(){return add(x)+v.size();}')
                last.write_text(common + 'static int x = 25; constexpr std::string_view v="second";'
                                'int f();int main(){return f()+add(x)+v.size();}')
                result = json.loads(tool("", "--run", "--json", first, last))
                self.assertEqual(result["result"], 42)
                for target in ("vm", host_target(tool)):
                    tool("", "-O2", "--target=" + target, first, last, "-o", exe)
                    if target == "vm":
                        self.assertEqual(json.loads(tool("vm", exe))["result"], 42)
                    else:
                        self.assertEqual(subprocess.run([exe], timeout=3).returncode, 42)
                objects = []
                for f in [first, last]:
                    out = f.with_suffix(".o")
                    tool("", "-c", f, "-o", out)
                    objects.append(out)
                tool("", *objects, "-o", exe)
                self.assertEqual(subprocess.run([exe], timeout=3).returncode, 42)
                err = json.loads(tool("", "--run", "--json", first, first, last, ok=False))
                self.assertEqual(err["code"], "E.link.odr")

        def test_concurrent_streams_and_facets(self):
            for name in ("sync", "locale"):
                src = ROOT / f"tests/programs/{name}_threads.cpp"
                with tempfile.TemporaryDirectory() as tmp:
                    exe = Path(tmp) / name
                    for opt in ("-O0", "-O2"):
                        tool("", opt, src, "-o", exe)
                        for attempt in range(3):
                            with self.subTest(name=name, opt=opt, attempt=attempt):
                                self.assertEqual(subprocess.run([exe], timeout=30).returncode, 0)

        def test_stop_threads(self):
            with tempfile.TemporaryDirectory() as tmp:
                src = ROOT / "tests/programs/stop_threads.cpp"
                exe = Path(tmp) / "stops"
                for year in (20, 26):
                    for opt in ("-O0", "-O2"):
                        with self.subTest(year=year, opt=opt):
                            tool("", f"-std=c++{year}", opt, src, "-o", exe)
                            self.assertEqual(subprocess.run([exe], timeout=15).returncode, 0)

        def test_blocking_synchronization(self):
            with tempfile.TemporaryDirectory() as tmp:
                for name in ("atomic_waiters", "atomic_records", "atomic_smart",
                             "barrier_threads", "mutex_threads", "condition_threads",
                             "future_threads", "wait_deadlines"):
                    src = ROOT / f"tests/programs/{name}.cpp"
                    exe = Path(tmp) / name
                    for opt in ("-O0", "-O2"):
                        with self.subTest(program=name, opt=opt):
                            tool("", opt, src, "-o", exe)
                            self.assertEqual(subprocess.run([exe], timeout=15).returncode, 0)

        def test_worker_threads(self):
            with tempfile.TemporaryDirectory() as tmp:
                for name in ("worker_threads", "static_guards"):
                    src = ROOT / f"tests/programs/{name}.cpp"
                    exe = Path(tmp) / name
                    for opt in ("-O0", "-O2"):
                        with self.subTest(program=name, opt=opt):
                            tool("", opt, src, "-o", exe)
                            self.assertEqual(subprocess.run([exe], timeout=15).returncode, 0)

        def test_execution_threads(self):
            with tempfile.TemporaryDirectory() as tmp:
                for name in ("execution_threads", "parallel_scheduler", "execution_tasks"):
                    src = ROOT / f"tests/programs/{name}.cpp"
                    exe = Path(tmp) / name
                    for opt in ("-O0", "-O2"):
                        tool("", "-std=c++26", opt, src, "-o", exe)
                        for run in range(3):
                            with self.subTest(program=name, opt=opt, run=run):
                                self.assertEqual(subprocess.run([exe], timeout=15).returncode, 0)

        def test_safe_reclamation(self):
            src = ROOT / "tests/programs/reclamation.cpp"
            with tempfile.TemporaryDirectory() as tmp:
                exe = Path(tmp) / "reclaim"
                for opt in ("-O0", "-O2"):
                    tool("", "-std=c++26", opt, src, "-o", exe)
                    for run in range(3):
                        with self.subTest(opt=opt, run=run):
                            self.assertEqual(subprocess.run([exe], timeout=15).returncode, 0)

        def test_thread_exceptions(self):
            with tempfile.TemporaryDirectory() as tmp:
                src = ROOT / "tests/programs/exception_threads.cpp"
                exe = Path(tmp) / "exceptions"
                for opt in ("-O0", "-O2"):
                    tool("", opt, src, "-o", exe)
                    for attempt in range(3):
                        with self.subTest(opt=opt, attempt=attempt):
                            self.assertEqual(subprocess.run([exe], timeout=10).returncode, 0)

        def test_thread_storage_duration(self):
            with tempfile.TemporaryDirectory() as tmp:
                src = ROOT / "tests/programs/local_threads.cpp"
                exe = Path(tmp) / "threads"
                for opt in ("-O0", "-O2"):
                    tool("", opt, src, "-o", exe)
                    with self.subTest(opt=opt):
                        self.assertEqual(subprocess.run([exe], timeout=10).returncode, 0)

        def test_compiler_barriers(self):
            source = """#include <intrin.h>
#include <intrin.h>
template<class T> const T& keep(const T& value) {
  const volatile void* volatile p = __builtin_addressof(value);
  static_cast<void>(p);
  _ReadWriteBarrier();
  return value;
}
int main() {
  int n = 40;
  _ReadBarrier();
  n += 2;
  _WriteBarrier();
  return keep(n);
}
"""
            for year in (20, 23, 26):
                mode = f"-std=c++{year}"
                with self.subTest(year=year):
                    data = json.loads(tool("", mode, "--emit-ir", "-", input=source))
                    functions = {f["name"]: f["code"] for f in data["functions"]}
                    for name in ("_ReadBarrier", "_WriteBarrier", "_ReadWriteBarrier"):
                        target, = (i["symbol"] for i in functions[name] if i["op"] == "call")
                        self.assertIn("atomic_fence", {i["op"] for i in functions[target]})
                    run = json.loads(tool("", mode, "-O2", "--run", "--json", "-", input=source))
                    self.assertEqual(run["result"], 42)

        def test_concurrent_atomic_updates(self):
            with tempfile.TemporaryDirectory() as tmp:
                src = ROOT / "tests/programs/atomic_threads.cpp"
                exe = Path(tmp) / "counter"
                for opt in ("-O0", "-O2"):
                    tool("", opt, src, "-o", exe)
                    for _ in range(3):
                        self.assertEqual(subprocess.run([exe], timeout=10).returncode, 0)

        def test_pool_policy(self):
            src = ROOT / "tests/programs/pool_policy.cpp"
            with tempfile.TemporaryDirectory() as tmp:
                exe = Path(tmp) / "chunks"
                for opt in ("-O0", "-O2"):
                    result = json.loads(tool("", "--run", "--json", opt, src))
                    self.assertEqual(result["result"], 0)
                    tool("", opt, src, "-o", exe)
                    self.assertEqual(subprocess.run([exe], timeout=5).returncode, 0)

        def test_replacement_allocation_policy(self):
            # [allocator.members] leaves call frequency unspecified.
            # cfcpp deliberately performs the observable replacement calls.
            cases = ("allocator-storage-replace", "allocator-storage-failure",
                     "class-new-coroutine-failure", "class-new-replace-nothrow",
                     "algorithm-storage-failure")
            with tempfile.TemporaryDirectory() as tmp:
                exe = Path(tmp) / "allocate"
                for name in cases:
                    source = ROOT / "tests/programs" / (name + ".cpp")
                    for opt in ("-O0", "-O2"):
                        with self.subTest(source=name, opt=opt):
                            actual = json.loads(tool("", "--run", "--json", opt, source))
                            self.assertEqual((actual["result"], actual["stdout"], actual["stderr"]),
                                             (42, "", ""))
                            tool("", opt, source, "-o", exe)
                            native = subprocess.run([exe], timeout=10, capture_output=True)
                            self.assertEqual((native.returncode, native.stdout, native.stderr),
                                             (42, b"", b""))

        def test_synchronized_pool_and_default_resource(self):
            with tempfile.TemporaryDirectory() as tmp:
                src = ROOT / "tests/programs/pool_threads.cpp"
                exe = Path(tmp) / "pool"
                for opt in ("-O0", "-O2"):
                    tool("", opt, src, "-o", exe)
                    for attempt in range(3):
                        with self.subTest(opt=opt, attempt=attempt):
                            result = subprocess.run([exe], timeout=15)
                            self.assertEqual(result.returncode, 0)

        def test_shared_ownership_race(self):
            with tempfile.TemporaryDirectory() as tmp:
                src = ROOT / "tests/programs/shared_threads.cpp"
                exe = Path(tmp) / "promote"
                for opt in ("-O0", "-O2"):
                    tool("", opt, src, "-o", exe)
                    for attempt in range(3):
                        with self.subTest(opt=opt, attempt=attempt):
                            result = subprocess.run([exe], timeout=12)
                            self.assertEqual(result.returncode, 0)

        def test_inline_object_identity(self):
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                common = ("extern int calls; int init(); inline int shared = init(); "
                          "inline int& access() { static int n = init(); return n; } ")
                first = root / "a.cpp"
                last = root / "b.cpp"
                first.write_text(common + "int calls = 0; int init() { ++calls; return 20; } "
                                 "int* global_addr() { return &shared; } "
                                 "int* local_addr() { return &access(); }")
                last.write_text(common + "int* global_addr(); int* local_addr(); int main() { "
                                "if (&shared != global_addr() || &access() != local_addr()) return 1; "
                                "return shared + access() + calls; }")
                result = json.loads(tool("", "--run", "--json", first, last))
                self.assertEqual(result["result"], 42)
                objects = []
                for src in (first, last):
                    obj = src.with_suffix(".o")
                    tool("", "-O2", "-c", src, "-o", obj)
                    objects.append(obj)
                exe = root / "app"
                tool("", *objects, "-o", exe)
                self.assertEqual(subprocess.run([exe], timeout=3).returncode, 42)

        def test_cross_unit_termination(self):
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                install = root / "install.cpp"
                fail = root / "fail.cpp"
                install.write_text("""#include <exception>
#include <cstdlib>
void stop() {
    if (!std::current_exception()) std::_Exit(1);
    try { throw; } catch(int n) { std::_Exit(n); }
    std::_Exit(2);
}
void install() { std::set_terminate(stop); }
""")
                fail.write_text("""void install();
void fail() { throw 42; }
void violation() noexcept { fail(); }
int main() { install(); violation(); return 1; }
""")
                result = json.loads(tool("", "--run", "--json", install, fail))
                self.assertEqual(result["result"], 42)
                objects = []
                for source in (install, fail):
                    obj = source.with_suffix(".o")
                    tool("", "-O2", "-c", source, "-o", obj)
                    objects.append(obj)
                for order in (objects, objects[::-1]):
                    exe = root / "app"
                    tool("", *order, "-o", exe)
                    self.assertEqual(subprocess.run([exe], timeout=5).returncode, 42)

        def test_cross_unit_exceptions(self):
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                common = "struct Error { int code; }; "
                files = [root / name for name in ("first.cpp", "second.cpp", "last.cpp")]
                files[0].write_text(common + "void raise_error() { throw Error{42}; }")
                files[1].write_text("void raise_error(); int call() { raise_error(); return 1; }")
                files[2].write_text(common + "int call(); int main() { try { return call(); } "
                                    "catch (const Error& e) { return e.code; } }")
                result = json.loads(tool("", "--run", "--json", *files))
                self.assertEqual(result["result"], 42)
                objects = []
                for file in files:
                    obj = file.with_suffix(".o")
                    tool("", "-O2", "-c", file, "-o", obj)
                    objects.append(obj)
                exe = root / "app"
                tool("", *objects, "-o", exe)
                self.assertEqual(subprocess.run([exe], timeout=5).returncode, 42)

        def test_semantics(self):
            samples = [
                ("constexpr auto add(auto x,auto y){return x+y;} static_assert(add(20,22)==42); int main(){return add(41,1L);}",42),
                ("void increment(auto&& x){++x;}int main(){int n=41;increment(n);return n;}",42),
                ("struct B{int sum(auto x,auto y){return x+y;}};int main(){B b; return b.sum(2,40);}",42),
                ("int main(){ int x=4; int y=0; return x ? 42 : 1/y; }", 42),
                ("int main(){ int a=5; int& r=a; r++; return a; }", 6),
                ("int main(){ int *p=new int[2]{}; p[0]=5; int n=p[0]+p[1];delete[] p;return n;}", 5),
                ("consteval int f(int n){return n+1;}int main(){return f(41);}", 42),
                ("constexpr int f(){if consteval {return 1;}else{return 2;}}static_assert(f()==1);int main(){return f();}", 2),
                ("int main(){int x=1; switch(x){case 1:x+=4;break;default:x=7;}return x;}", 5),
                ("int main(){int i=0;do{++i;}while(i<7);return i;}", 7),
                ("int main(){return int(2.5*10.0 + 17.0);}", 42),
                ("int main(){int n=0; if(false && ++n) return 2; if(true || ++n)return n;}", 0),
                ("int main(){unsigned n=0; return --n==4294967295u;}", 1),
            ]
            for source, expected in samples:
                with self.subTest(source=source):
                    result = json.loads(tool("", "--run", "--json", "-", input=source))
                    self.assertEqual(result["result"], expected)

        def test_ill_formed(self):
            bad = [
                "struct B{int* x;}; constexpr B f(){int n=1;return {&n};} constexpr B b=f();",
                "struct B{int n;constexpr B(){}};constexpr B b{};",
                "int f(); constinit int bad = f();", "int main(){constinit int n=0;}",
                "static_assert(2+2==5);", "int main(){return missing;}",
                "int main(){const int x=1;x=2;}", "int main(){int x{4.3};}",
                "constexpr int n = 1/0;", "int main(){int x; int x;}",
                "int main(){int n=1; return []{return n;}();}",
                "int main(){int n=1; return [n]{return ++n;}();}",
                "int main(){int n=1; return [n,n]{return n;}();}",
                "int main(){int n=1; int (*p)()=[n]{return n;};}",
                "int main(){int& p=42;}", "int main(){break;}", "int f(){return;}",
                "consteval int f(int n){return n+1;}int main(){int x=1;return f(x);}",
            ]
            for src in bad:
                with self.subTest(source=src):
                    diag = json.loads(tool("check", "-", input=src, ok=False))
                    self.assertEqual(diag["severity"], "error")
                    self.assertEqual(diag["location"]["line"], 1)

        def test_target_inline_bodies(self):
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                include = root / "c++/include"
                include.mkdir(parents=True)
                path = include / "fixture"
                path.write_text("""#define DEFINE_USER inline int user() { return missing; }
inline int dormant() { return missing; }
struct A { int get() const { return 42; } };
inline int chosen() { return A{}.get(); }
""")
                option = f"--resource-dir={root}"
                main = '#include <fixture>\nint main() { return chosen(); }\n'
                report = json.loads(tool("", option, "--run", "--json", "-", input=main))
                self.assertEqual(report["result"], 42)
                for flags, code in [(["--eager-library"], main),
                                    ([], main.replace("return chosen()", "return dormant()"))]:
                    diag = json.loads(tool("check", option, *flags, "--json", "-", input=code, ok=False))
                    self.assertEqual(diag["code"], "E.lookup.name")
                    self.assertEqual(Path(diag["location"]["file"]), path)
                    self.assertEqual(diag["location"]["line"], 2)
                # A presumed path or a macro defined in a target header must
                # not change the checking of an unused function in user code.
                for text in [f'#line 7 "{path.as_posix()}"\ninline int user() {{ return missing; }}\n',
                             "#include <fixture>\nDEFINE_USER\n"]:
                    diag = json.loads(tool("check", option, "--json", "-", input=text, ok=False))
                    self.assertEqual(diag["code"], "E.lookup.name")
                path.write_text("inline int bad() { return missing; }\n")
                user = root / "user.cpp"
                user.write_text('#include <fixture>\n')
                diag = json.loads(tool("check", "-I", include, "--json", user, ok=False))
                self.assertEqual(diag["code"], "E.lookup.name")

        def test_target_inline_forward(self):
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                include = root / "c++/include"
                include.mkdir(parents=True)
                (include / "fixture").write_text("""inline int late();
int addressed();
struct Reader { virtual int get() const { return late(); } };
int (*ptr)() = addressed;
inline int late() { return 40; }
inline int addressed() { return 2; }
""")
                code = """#include <fixture>
int read(const Reader &r) { return r.get() + ptr(); }
int main() { return read(Reader{}); }
"""
                for flags in ([], ["--eager-library"]):
                    report = json.loads(tool("", f"--resource-dir={root}", *flags,
                                             "--run", "--json", "-", input=code))
                    self.assertEqual(report["result"], 42)

        def test_target_inline_virtuals(self):
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                include = root / "c++/include"
                include.mkdir(parents=True)
                (include / "fixture").write_text("""struct Parent {
  virtual int value() const;
  virtual ~Parent();
};
inline int Parent::value() const { return 1; }
inline Parent::~Parent() {}
struct Child : Parent {
  int value() const override;
};
inline int Child::value() const { return 42; }
""")
                code = """#include <fixture>
int read(const Parent &p) { return p.value(); }
int main() { Child object; return read(object); }
"""
                for flags in ([], ["--eager-library"]):
                    report = json.loads(tool("", f"--resource-dir={root}", *flags,
                                             "--run", "--json", "-", input=code))
                    self.assertEqual(report["result"], 42)

        def test_target_eager_parity(self):
            code = """#include <string>
#include <stdexcept>
int main() {
  try {
    std::string value = std::to_string(-42);
    return -std::stoi(value);
  } catch (const std::logic_error&) { return 1; }
}
"""
            for flags in ([], ["--eager-library"]):
                report = json.loads(tool("", *flags, "--run", "--json", "-", input=code))
                self.assertEqual((report["result"], report["stdout"], report["stderr"]), (42, "", ""))

        def test_headers(self):
            for year, count in [(20, 124), (23, 134), (26, 144)]:
                with self.subTest(year=year):
                    data = json.loads(tool("check", "--headers", f"-std=c++{year}"))
                    self.assertEqual(data["total"], count)
                    self.assertEqual(count, data["missing"] + data["rejected"] + data["accepted"])
                    self.assertEqual([h for h in data["headers"] if h["status"] == "rejected"], [])
                    self.assertEqual(len({h["name"] for h in data["headers"]}), count)
                    accepted = {h["name"] for h in data["headers"] if h["status"] == "accepted"}
                    self.assertEqual(len(accepted), count)
                    self.assertIn("chrono", accepted)
                    self.assertTrue({"thread", "stop_token", "barrier", "latch", "semaphore"} <= accepted)
                    self.assertTrue({"mutex", "shared_mutex", "condition_variable", "future"} <= accepted)
                    self.assertTrue({"ctime", "time.h", "clocale", "locale.h", "cinttypes",
                                     "inttypes.h", "ctype.h", "cuchar", "uchar.h", "cwchar",
                                     "wchar.h", "cwctype", "wctype.h"} <= accepted)
                    self.assertEqual("mdspan" in accepted, year >= 23)
                    self.assertEqual("stdfloat" in accepted, year >= 23)
                    self.assertEqual("flat_map" in accepted, year >= 23)
                    self.assertEqual("flat_set" in accepted, year >= 23)
                    self.assertEqual("linalg" in accepted, year >= 26)
                    self.assertEqual("hive" in accepted, year >= 26)
                    self.assertEqual("text_encoding" in accepted, year >= 26)
                    self.assertIn("regex", accepted)
                    self.assertIn("filesystem", accepted)
                    self.assertTrue({"cfenv", "fenv.h"} <= accepted)
                    self.assertTrue({"csignal", "signal.h"} <= accepted)
                    self.assertTrue({"csetjmp", "setjmp.h"} <= accepted)
                    self.assertEqual("stacktrace" in accepted, year >= 23)
                    self.assertEqual("debugging" in accepted, year >= 26)
                    self.assertEqual("simd" in accepted, year >= 26)
                    self.assertEqual("contracts" in accepted, year >= 26)
                    self.assertEqual("meta" in accepted, year >= 26)
                    self.assertEqual("hazard_pointer" in accepted, year >= 26)
                    self.assertEqual("rcu" in accepted, year >= 26)
                    self.assertEqual("codecvt" in accepted, year < 26)
                    self.assertEqual("strstream" in accepted, year < 26)
                    self.assertEqual("stdatomic.h" in accepted, year >= 23)
                    self.assertEqual("stdbit.h" in accepted, year >= 26)
                    self.assertIn("tgmath.h", accepted)
                    self.assertTrue({"array", "string", "vector", "iostream", "stdio.h",
                                     "random", "cmath", "math.h", "complex", "complex.h",
                                     "valarray", "execution", "map", "set",
                                     "unordered_map", "unordered_set"} <= accepted)
            without = json.loads(tool("check", "--headers", "-nostdinc"))
            self.assertEqual(without["total"], without["missing"])

        def test_namespace_lookup_identity(self):
            declarations = """namespace A { int x = 1; struct X {}; }
namespace B { int x = 2; struct X {}; }
"""
            for use in ("using namespace A; using namespace B; int f(){return x;}",
                        "int f(){using namespace B; using namespace A; return x;}",
                        "using namespace A; using namespace B; X value;",
                        "namespace C {using namespace A; using namespace B;} int f(){return C::x;}",
                        "namespace C {using namespace A; using namespace B;} using Alias = C::X;"):
                with self.subTest(use=use):
                    result = json.loads(tool("check", "--matrix", "-", input=declarations + use))
                    for row in result["sources"][0]["modes"]:
                        error = row["diagnostic"]
                        self.assertEqual(error["code"], "E.lookup.ambiguous")
                        name = "X" if "X" in use else "x"
                        self.assertEqual(error["location"]["column"], use.rindex(name) + 1)
                        for ns in ("A", "B"):
                            self.assertIn(ns + "::" + name, error["message"])
            controls = """namespace A { int x = 40; struct X {}; int f(int){return 1;} }
namespace B { using A::x; using A::X; int f(double){return 0;} }
namespace C { using namespace A; using namespace B; }
namespace D { using namespace C; int x = 1; int local(){return x;} }
using namespace C;
X value;
int main(){return x + f(0) + D::local();}
"""
            for year in (20, 23, 26):
                run = json.loads(tool("", "--run", "--json", f"-std=c++{year}", "-", input=controls))
                self.assertEqual(run["result"], 42)

        def test_matrix(self):
            src = "constexpr int f(){ if consteval {return 2;} return 1; }"
            modes = json.loads(tool("check", "--matrix", "-", input=src))["sources"][0]["modes"]
            self.assertEqual([m["status"] for m in modes], ["rejected", "accepted", "accepted"])
            self.assertEqual(modes[0]["diagnostic"]["code"], "E.version")

        def test_c_headers(self):
            src = """#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <iso646.h>
#include <assert.h>
#define NDEBUG
#include <assert.h>
int main(){ int32_t n = -42; assert(++n); if(true and n < 0) printf("%d", abs(n)); }
"""
            result = json.loads(tool("", "--run", "--json", "-", input=src))
            self.assertEqual((result["result"], result["stdout"]), (0, "42"))

        def test_library_call_sites(self):
            cases = ROOT / "tests/conformance/cases/vm"
            for suffix, reason, header in [
                ("origin", "precondition", "range_iota"),
                ("direct", "overflow", "iota_iterator"),
                ("nested", "overflow", "iota_iterator"),
                ("cb", "overflow", "invoke_traits"),
            ]:
                with self.subTest(suffix=suffix):
                    source = cases / f"view-iota-{suffix}.cpp"
                    line, = [i for i, text in enumerate(source.read_text().splitlines(), 1)
                             if "// cf-fail" in text]
                    ir = tool("fe", "--target=vm", "-std=c++23", source)
                    optimized = tool("opt", "-O2", "-", input=ir)
                    image = tool("codegen", "-o", "-", input=optimized)
                    diag = json.loads(tool("vm", "--json", input=image, ok=False))
                    self.assertEqual(diag["code"], "E.vm.ub." + reason)
                    self.assertEqual(diag["location"]["line"], line)
                    self.assertEqual(Path(diag["location"]["file"]), source)
                    notes = [Path(note["location"]["file"]).name for note in diag["notes"]]
                    self.assertEqual(notes[0], header)
                    if suffix == "nested":
                        self.assertIn("ranges_operations", notes[1:])
                    if suffix == "cb":
                        self.assertEqual(notes[-1], source.name)

        def test_assertion_messages(self):
            cases = ROOT / "tests/conformance/cases/diagnostics"
            for suffix, text in (
                ("length", "abc"), ("empty", ""), ("zero", r"a\0bc"),
                ("encoding", r"a\xff!"), ("unicode", "你好"), ("offset", "xyz"),
                ("temporary", "abc"), ("array", "xyz"), ("view", "hello"),
                ("suffix", "hello"), ("string", "a string message exceeding inline storage"),
                ("concat", "abcxyz"), ("container", "Yes"), ("newline", "x\ny"),
                ("static", "ABC"), ("rvalue", "RVAL"), ("conversions", "ok"),
                ("instantiation", "missing"), ("local", "note"),
            ):
                with self.subTest(suffix=suffix):
                    path = cases / f"assert-message-{suffix}.cpp"
                    diag = json.loads(tool("check", "-std=c++26", "--json", path, ok=False))
                    self.assertEqual(diag["code"], "E.static_assert")
                    self.assertEqual(diag["message"],
                                     "static assertion failed" + (": " + text if text else ""))

        def test_library_mandate_notes(self):
            cases = ROOT / "tests/conformance/cases/diagnostics"
            for suffix, header in [("checked-bool", "stdckdint.h"), ("gcd-bool", "numeric")]:
                with self.subTest(suffix=suffix):
                    path = cases / f"numeric-{suffix}.cpp"
                    line, = [i for i, text in enumerate(path.read_text().splitlines(), 1)
                             if "// cf-fail" in text]
                    diag = json.loads(tool("check", "-std=c++26", "--json", path, ok=False))
                    self.assertEqual(diag["code"], "E.static_assert")
                    self.assertEqual(Path(diag["location"]["file"]), path)
                    self.assertEqual(diag["location"]["line"], line)
                    note, = [n for n in diag["notes"] if "library requirement" in n["message"]]
                    self.assertEqual(Path(note["location"]["file"]).name, header)
                    self.assertGreater(note["location"]["line"], 0)

        def test_final_instantiation_diagnostics(self):
            source = """template<class T> int inner() { return T::value; }
template<class T> int read() { return inner<T>(); }
struct Use {
  struct Key;
  inline static int a = read<Key>();
  inline static int b = read<Key>();
};
"""
            for year in (20, 23, 26):
                with self.subTest(year=year):
                    flags = [f"-std=c++{year}", "--json", "-"]
                    problem = json.loads(tool("check", *flags, ok=False, input=source))
                    self.assertEqual(problem["code"], "E.lookup.name")
                    uses = [(note["location"]["line"], note["message"])
                            for note in problem["notes"] if "instantiation of" in note["message"]]
                    self.assertEqual([line for line, _ in uses], [2, 5])
                    self.assertIn("inner", uses[0][1])
                    self.assertIn("read", uses[1][1])

        def test_delayed_body_keeps_enclosing_uses(self):
            source = """template<class T> int leaf(T t) { return t.missing; }
template<class T> auto inner(T t) { return leaf(t); }
template<class T> auto outer(T t) { return inner(t); }
struct X {};
int first() { return outer(X{}); }
int second() { return outer(X{}); }
"""
            for year in (20, 23, 26):
                with self.subTest(year=year):
                    flags = [f"-std=c++{year}", "--json", "-"]
                    problem = json.loads(tool("check", *flags, ok=False, input=source))
                    self.assertEqual(problem["code"], "E.lookup.member")
                    self.assertEqual(problem["location"]["line"], 1)
                    uses = [(note["location"]["line"], note["message"])
                            for note in problem["notes"] if "instantiation of" in note["message"]]
                    self.assertEqual([line for line, _ in uses], [2, 3, 5])
                    for (_, message), name in zip(uses, ("leaf", "inner", "outer")):
                        self.assertIn(name, message)

        def test_virtual_owner_requires_complete_delete(self):
            source = """#include <memory>
struct Resource;
struct Base { virtual ~Base() = default; };
struct Owner : Base { std::unique_ptr<Resource> resource; };
"""
            for year in (20, 23, 26):
                with self.subTest(year=year):
                    flags = [f"-std=c++{year}", "--json", "-"]
                    tool("check", *flags, input=source + "static_assert(sizeof(Owner) > 0);")
                    diag = json.loads(tool("check", *flags, ok=False,
                                           input=source + "void use() { Owner o; }"))
                    self.assertEqual(diag["code"], "E.sema")
                    self.assertIn("complete type", diag["message"])
                    notes = diag["notes"]
                    self.assertTrue(any("default_delete<Resource>" in n["message"]
                                        for n in notes), diag)
                    self.assertTrue(any(n["location"]["line"] == 5 and
                                        "~unique_ptr" in n["message"] for n in notes), diag)

        def test_library_diagnostics(self):
            for header, src, reason in [
                ("vector", "std::vector<int> v{1, 2}; return v[2];", "precondition"),
                ("vector", "std::vector<int> v{1}; auto p=v.data(); v.reserve(9); return *p;", "lifetime"),
                ("string", 'auto p=std::string("hi").data(); return *p;', "lifetime"),
                ("string", 'auto p=std::string("hi").data(); p[0]=1;', "lifetime"),
                ("cstdio", 'char b[2]; return std::snprintf(b,4,"hello");', "bounds"),
            ]:
                with self.subTest(code=src):
                    text = f"#include <{header}>\nint main(){{{src}}}"
                    diag = json.loads(tool("", "--run", "--json", "-", input=text, ok=False))
                    self.assertEqual(diag["code"], "E.vm.ub." + reason)

        def test_ub(self):
            bad = [
                ("int a[3]={1,2,3};return a[3];", "bounds"),
                ("int n=0; return n++ + n++;", "unsequenced"),
                ("int x=2147483647; ++x;return 0;", "overflow"),
                ("int *p=new int(42);delete p;return *p;", "lifetime"),
                ("int *p;{int n=3;p=&n;}return *p;", "lifetime"),
                ("int *p=new int(42);delete[] p;", "deallocation"),
                ("int n=1; return n<<32;", "shift"),
                ("int n=0; return 42/n;", "division"),
                ("int n; return n;", "uninitialized"),
                ("int *p=nullptr; return *p;", "null"),
                ("int a=1; int b=3; return &a-&b;", "pointer-difference"),
            ]
            for code, reason in bad:
                with self.subTest(code=code):
                    src = f"int main() {{\n{code}\n}}"
                    result = json.loads(tool("", "--run", "-O2", "--json", "-", input=src, ok=False))
                    self.assertEqual(result["code"], "E.vm.ub." + reason)
                    self.assertEqual(result["location"]["line"], 2)

    return Source
