#include "ir/choices.hpp"
#include <algorithm>
#include <climits>
#include <span>

namespace cf {
vector<unsigned> source_order(size_t count) {
  vector<unsigned> order;
  for (size_t i = 0; i < count; ++i)
    order.push_back(unsigned(i + 1));
  return order;
}

bool CreationSet::advance() {
  if (kind != Kind::UnionArray) {
    if (all_first) {
      if (!mask)
        return false;
      --mask;
      return true;
    }
    if (mask >= 1u)
      return false;
    ++mask;
    return true;
  }
  unsigned end = 1u << elements;
  for (auto next = mask;;) {
    if (all_first) {
      if (!next)
        return false;
      --next;
    } else if (++next >= end)
      return false;
    if (next & (1u << assigned)) {
      mask = next;
      return true;
    }
  }
}

size_t Decision::remaining(bool exploring) const {
  if (creation.elements) {
    if (!exploring)
      return creation.kind == CreationSet::Kind::UnionArray
                 ? (1u << (creation.elements - 1)) - 1
                 : 1;
    auto set = creation;
    size_t count = 0;
    while (set.advance())
      ++count;
    return count;
  }
  if (!runnable.empty()) {
    if (!exploring)
      return runnable.size() - 1;
    auto it = std::ranges::find(runnable, thread);
    return it == runnable.end() ? 0 : size_t(runnable.end() - it - 1);
  }
  auto items = exploring ? order : source_order(order.size());
  size_t count = 0;
  while (std::next_permutation(items.begin(), items.end()))
    ++count;
  return count;
}

bool Decision::advance() {
  if (creation.elements)
    return creation.advance();
  if (runnable.empty())
    return std::next_permutation(order.begin(), order.end());
  auto it = std::ranges::find(runnable, thread);
  if (it == runnable.end() || ++it == runnable.end())
    return false;
  thread = *it;
  return true;
}

Result<void> AnalysisOptions::validate() const {
  if ((model != Model::Arguments && !threads() && !objects()) || !quantum ||
      quantum > 4096 || (!threads() && quantum != 256))
    return failure("invalid analysis model or quantum", "E.analysis.options");
  if (mode != Mode::Record && mode != Mode::Replay && mode != Mode::Explore)
    return failure("invalid analysis mode", "E.analysis.options");
  if (!max_paths || max_paths > 16 || !max_choices || max_choices > 64 ||
      (mode != Mode::Explore && max_paths != 1))
    return failure("invalid analysis bounds", "E.analysis.options");
  if ((mode != Mode::Replay && !choices.empty()) ||
      choices.size() > max_choices)
    return failure("invalid replay sequence", "E.analysis.options");
  unsigned occurrence = 0;
  for (auto &choice : choices) {
    auto &set = choice.creation;
    if (objects()) {
      ++occurrence;
      bool valid_set =
          set.kind == CreationSet::Kind::UnionArray
              ? (set.elements >= 2 &&
                 set.elements <= CreationSet::max_elements &&
                 set.assigned < set.elements &&
                 set.mask < (1u << set.elements) &&
                 (set.mask & (1u << set.assigned)))
              : ((set.kind == CreationSet::Kind::Allocation ||
                  set.kind == CreationSet::Kind::ByteCopy) &&
                 set.elements == 1 && set.assigned == 0 && set.mask <= 1u);
      if (choice.site.empty() || choice.occurrence != occurrence ||
          !choice.order.empty() || !choice.runnable.empty() || choice.from ||
          !choice.thread || choice.thread > 100000001 || !choice.step ||
          choice.step > 100000000 || set.element_type.empty() || !valid_set)
        return failure("invalid replay object set", "E.analysis.options");
      continue;
    }
    if (set.elements || set.assigned || set.mask || !set.element_type.empty() ||
        set.all_first || set.kind != CreationSet::Kind::UnionArray)
      return failure("unexpected object set", "E.analysis.options");
    if (threads()) {
      auto &ready = choice.runnable;
      ++occurrence;
      if (choice.site.empty() || choice.occurrence != occurrence ||
          !choice.order.empty() || ready.size() < 2 ||
          ready.size() > ir::RaceDetector::max_threads || !choice.from ||
          choice.from > 100000001 || !choice.step || choice.step > 100000000 ||
          std::ranges::find(ready, choice.thread) == ready.end())
        return failure("invalid replay schedule", "E.analysis.options");
      auto sorted = ready;
      std::ranges::sort(sorted);
      if (!sorted.front() || sorted.back() > 100000001 ||
          std::adjacent_find(sorted.begin(), sorted.end()) != sorted.end())
        return failure("invalid runnable threads", "E.analysis.options");
      continue;
    }
    if (choice.site.empty() || !choice.occurrence || choice.order.size() < 2 ||
        choice.order.size() > max_arguments || !choice.runnable.empty() ||
        choice.thread || choice.step || choice.from)
      return failure("invalid replay choice", "E.analysis.options");
    auto order = choice.order;
    std::ranges::sort(order);
    if (order != source_order(order.size()))
      return failure("invalid argument permutation", "E.analysis.options");
  }
  return {};
}

namespace ir {
namespace {
bool movable(const Inst &x) {
  // Each argument must have one straight-line evaluation. A callee can
  // suspend the frame. Its own instruction order lives in its own frame.
  return !terminal(x.op) && x.op != Label && x.op != Alloc &&
         x.op != SaveContext && x.op != End && x.op != Indirect &&
         x.op != VaStart && x.op != VaArg && x.op != VaCopy && x.op != VaEnd;
}

string_view obstruction(std::span<const Inst> code, const ArgumentSite &site) {
  // A shared address or cached subexpression may have been emitted only
  // once. No order may move a read ahead of its register definition.
  int low = INT_MAX, high = 0;
  for (size_t i = 0; i < site.arguments.size(); ++i) {
    auto first = site.arguments[i].offset, last = site.end(i);
    if (first >= last || last > code.size())
      return "empty-region";
    int next_low = low, next_high = high;
    for (auto &x : code.subspan(first, last - first)) {
      if (!movable(x))
        return "unsupported-instruction";
      for (int id : x.args)
        if (id >= low && id <= high)
          return "shared-register";
      if (x.dst) {
        next_low = std::min(next_low, x.dst);
        next_high = std::max(next_high, x.dst);
      }
    }
    low = next_low;
    high = next_high;
  }
  return {};
}

struct Interval {
  size_t begin;
  const ArgumentSite *site;
  size_t end() const { return begin + site->size; }
  bool contains(size_t first, size_t last) const {
    if (last > end())
      return false;
    for (auto &arg : site->arguments)
      if (first < begin + arg.offset && begin + arg.offset < last)
        return false;
    return true;
  }
};
} // namespace

unsigned ChoicePlan::exclude(ExcludedCall call) {
  excluded.push_back(std::move(call));
  return unsigned(excluded.size());
}

unsigned ChoicePlan::add(Function &fn, size_t first,
                         vector<ArgumentRegion> arguments, string callee,
                         Loc loc) {
  if (first >= fn.code.size() || arguments.size() < 2 ||
      arguments.size() > AnalysisOptions::max_arguments || arguments[0].offset)
    return exclude(
        {std::move(callee), std::move(loc), arguments.size(), "empty-region"});
  auto index = unsigned(sites.size()) + 1;
  ArgumentSite site{loc.str() + "#" + to_string(index),
                    std::move(callee),
                    std::move(loc),
                    std::move(arguments),
                    fn.code.size() - first,
                    fn.code[first].order_site};
  auto reason = obstruction(std::span(fn.code).subspan(first), site);
  if (!reason.empty())
    return exclude({std::move(site.callee), std::move(site.location),
                    site.arguments.size(), string(reason)});
  sites.push_back(std::move(site));
  fn.code[first].order_site = index;
  return 0;
}

void ChoicePlan::verify(const Module &module) const {
  for (auto &fn : module.functions)
    for (auto &x : fn.code) {
      if (x.order_site > sites.size())
        fail(x.loc, "unknown argument order site", "E.ir.analysis");
      if (x.excluded_call > excluded.size() ||
          (x.excluded_call && x.op != Call && x.op != Indirect))
        fail(x.loc, "invalid excluded call", "E.ir.analysis");
    }
  if (sites.empty())
    return;
  // Reversing every argument list flips the relative order of every
  // pair. Nested sites must fit in one argument of their parent. Apply
  // inner permutations first, preserving each argument as a whole.
  auto reversed = module;
  for (auto &fn : reversed.functions) {
    vector<Interval> active, intervals;
    for (size_t pc = 0; pc < fn.code.size(); ++pc) {
      while (!active.empty() && active.back().end() <= pc)
        active.pop_back();
      auto index = fn.code[pc].order_site;
      while (index) {
        const auto &site = sites[index - 1];
        if (site.inner >= index || site.arguments.size() < 2 ||
            site.arguments.size() > AnalysisOptions::max_arguments ||
            site.arguments.front().offset || site.size > fn.code.size() - pc ||
            !obstruction(std::span(fn.code).subspan(pc, site.size), site)
                 .empty())
          fail(site.location, "invalid argument interval", "E.ir.analysis");
        if (!active.empty() && !active.back().contains(pc, pc + site.size))
          fail(site.location, "crossing argument intervals", "E.ir.analysis");
        active.push_back({pc, &site});
        intervals.push_back(active.back());
        index = site.inner;
      }
    }
    while (!intervals.empty()) {
      auto [pc, site] = intervals.back();
      intervals.pop_back();
      auto first = fn.code.begin() + pc;
      for (size_t i = 0; i < site->arguments.size(); ++i)
        std::reverse(first + site->arguments[i].offset, first + site->end(i));
      std::reverse(first, first + site->size);
    }
  }
  reversed.verify();
}

size_t ArgumentSite::translate(const Decision &choice, size_t offset) const {
  for (auto position : choice.order) {
    auto i = position - 1;
    auto first = arguments[i].offset;
    auto count = end(i) - first;
    if (offset < count)
      return first + offset;
    offset -= count;
  }
  fail(location, "argument order left its interval", "E.ir.analysis");
}

bool ChoiceTrace::select(unsigned index, const ArgumentSite &site) {
  auto position = choices.size();
  auto replay = options.mode == AnalysisOptions::Mode::Replay;
  auto mismatch = [&](const string &reason) {
    fail(site.location, "choice " + to_string(position + 1) + ": " + reason,
         "E.analysis.replay");
  };
  if (replay && position >= prefix.size())
    mismatch("missing decision at " + site.id);
  if (position == options.max_choices) {
    ++beyond_bound;
    return false;
  }
  unsigned occurrence = ++occurrences[index];
  if (position < prefix.size()) {
    auto &expected = prefix[position];
    if (expected.site != site.id || expected.occurrence != occurrence)
      mismatch("expected " + expected.site + " occurrence " +
               to_string(expected.occurrence) + ", reached " + site.id +
               " occurrence " + to_string(occurrence));
    if (expected.order.size() != site.arguments.size())
      mismatch("wrong argument count at " + site.id);
    choices.push_back(expected);
    return !std::ranges::is_sorted(expected.order);
  }
  choices.push_back({site.id, occurrence, source_order(site.arguments.size())});
  return false;
}

unsigned ChoiceTrace::select_objects(string site, CreationSet set,
                                     unsigned thread, unsigned step,
                                     const Loc &loc) {
  auto position = choices.size();
  auto mismatch = [&](const string &reason) {
    fail(loc, "object choice " + to_string(position + 1) + ": " + reason,
         "E.analysis.replay");
  };
  if (options.mode == AnalysisOptions::Mode::Replay &&
      position >= prefix.size())
    mismatch("missing object set");
  if (position == options.max_choices) {
    ++beyond_bound;
    return set.mask;
  }
  if (position < prefix.size()) {
    auto &expected = prefix[position];
    auto &old = expected.creation;
    if (expected.site != site || expected.occurrence != position + 1 ||
        expected.step != step || expected.thread != thread ||
        old.kind != set.kind || old.elements != set.elements ||
        old.assigned != set.assigned || old.element_type != set.element_type)
      mismatch("array activation differs from the recorded path");
    set.mask = old.mask;
  }
  creations.locations.push_back(loc);
  auto mask = set.mask;
  choices.push_back({std::move(site),
                     unsigned(position + 1),
                     {},
                     {},
                     0,
                     step,
                     thread,
                     std::move(set)});
  return mask;
}

unsigned ChoiceTrace::select_thread(string_view site, unsigned from,
                                    unsigned step, vector<unsigned> runnable,
                                    const Loc &loc) {
  if (runnable.size() == 1)
    return runnable.front();
  auto position = choices.size();
  auto mismatch = [&](const string &reason) {
    fail(loc, "schedule choice " + to_string(position + 1) + ": " + reason,
         "E.analysis.replay");
  };
  if (options.mode == AnalysisOptions::Mode::Replay &&
      position >= prefix.size())
    mismatch("missing thread selection");
  if (position == options.max_choices) {
    ++beyond_bound;
    return runnable.front();
  }
  auto thread = runnable.front();
  if (position < prefix.size()) {
    auto &expected = prefix[position];
    if (expected.site != site || expected.occurrence != position + 1 ||
        expected.from != from || expected.step != step ||
        expected.runnable != runnable)
      mismatch("scheduler state differs from the recorded path");
    thread = expected.thread;
  }
  switches.push_back(loc);
  choices.push_back({string(site),
                     unsigned(position + 1),
                     {},
                     std::move(runnable),
                     from,
                     step,
                     thread});
  return thread;
}

size_t ChoiceTrace::instruction(const Function &fn, size_t pc,
                                ArgumentOrder &frame) {
  // The logical program counter advances once per guest instruction.
  // Each active permutation maps its own logical interval directly to
  // the original code, including after a call or a VM time slice.
  auto &active = frame.reordered;
  while (!active.empty() &&
         pc - active.back().start >= active.back().site->size)
    active.pop_back();
  size_t source = pc;
  auto index = fn.code[pc].order_site;
  if (!active.empty()) {
    auto &parent = active.back();
    auto offset =
        parent.site->translate(choices[parent.decision], pc - parent.start);
    source = parent.original + offset;
    index = offset ? fn.code[source].order_site : parent.site->inner;
  }
  while (index) {
    auto &site = plan.sites[index - 1];
    if (select(index, site)) {
      active.push_back({&site, pc, source, choices.size() - 1});
      auto offset = site.translate(choices.back(), 0);
      if (offset) {
        source += offset;
        index = fn.code[source].order_site;
        continue;
      }
    }
    index = site.inner;
  }
  if (auto call = fn.code[source].excluded_call) {
    ++excluded_calls;
    if (exclusions.size() < max_exclusions || exclusions.contains(call))
      ++exclusions[call];
    else
      ++unlisted;
  }
  return source;
}

Result<void> ChoiceTrace::finish() const {
  if (choices.size() < prefix.size())
    return failure("choice " + to_string(choices.size() + 1) +
                       ": unused decision at " + prefix[choices.size()].site,
                   "E.analysis.replay");
  return {};
}
} // namespace ir
} // namespace cf
