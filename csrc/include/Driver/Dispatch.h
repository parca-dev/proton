#ifndef PROTON_DRIVER_DISPATCH_H_
#define PROTON_DRIVER_DISPATCH_H_

#include <dlfcn.h>

#include "Utility/Env.h"
#include <atomic>
#include <stdexcept>
#include <string>

#define DISPATCH_ARGS_0()
#define DISPATCH_ARGS_1(t1) t1 v1
#define DISPATCH_ARGS_2(t1, t2) t1 v1, t2 v2
#define DISPATCH_ARGS_3(t1, t2, t3) t1 v1, t2 v2, t3 v3
#define DISPATCH_ARGS_4(t1, t2, t3, t4) t1 v1, t2 v2, t3 v3, t4 v4
#define DISPATCH_ARGS_5(t1, t2, t3, t4, t5) t1 v1, t2 v2, t3 v3, t4 v4, t5 v5
#define DISPATCH_ARGS_6(t1, t2, t3, t4, t5, t6)                                \
  t1 v1, t2 v2, t3 v3, t4 v4, t5 v5, t6 v6
#define DISPATCH_ARGS_7(t1, t2, t3, t4, t5, t6, t7)                            \
  t1 v1, t2 v2, t3 v3, t4 v4, t5 v5, t6 v6, t7 v7
#define DISPATCH_ARGS_8(t1, t2, t3, t4, t5, t6, t7, t8)                        \
  t1 v1, t2 v2, t3 v3, t4 v4, t5 v5, t6 v6, t7 v7, t8 v8
#define DISPATCH_ARGS_9(t1, t2, t3, t4, t5, t6, t7, t8, t9)                    \
  t1 v1, t2 v2, t3 v3, t4 v4, t5 v5, t6 v6, t7 v7, t8 v8, t9 v9
#define DISPATCH_ARGS_10(t1, t2, t3, t4, t5, t6, t7, t8, t9, t10)              \
  t1 v1, t2 v2, t3 v3, t4 v4, t5 v5, t6 v6, t7 v7, t8 v8, t9 v9, t10 v10
#define DISPATCH_ARGS_11(t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11)         \
  t1 v1, t2 v2, t3 v3, t4 v4, t5 v5, t6 v6, t7 v7, t8 v8, t9 v9, t10 v10,      \
      t11 v11
#define DISPATCH_ARGS_12(t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12)    \
  t1 v1, t2 v2, t3 v3, t4 v4, t5 v5, t6 v6, t7 v7, t8 v8, t9 v9, t10 v10,      \
      t11 v11, t12 v12
#define DISPATCH_ARGS_N(_12, _11, _10, _9, _8, _7, _6, _5, _4, _3, _2, _1, _0, \
                        N, ...)                                                \
  DISPATCH_ARGS##N
#define DISPATCH_ARGS(...)                                                     \
  DISPATCH_ARGS_N(_0, ##__VA_ARGS__, _12, _11, _10, _9, _8, _7, _6, _5, _4,    \
                  _3, _2, _1, _0)(__VA_ARGS__)

#define DISPATCH_VALS_0()
#define DISPATCH_VALS_1(t1) , v1
#define DISPATCH_VALS_2(t1, t2) , v1, v2
#define DISPATCH_VALS_3(t1, t2, t3) , v1, v2, v3
#define DISPATCH_VALS_4(t1, t2, t3, t4) , v1, v2, v3, v4
#define DISPATCH_VALS_5(t1, t2, t3, t4, t5) , v1, v2, v3, v4, v5
#define DISPATCH_VALS_6(t1, t2, t3, t4, t5, t6) , v1, v2, v3, v4, v5, v6
#define DISPATCH_VALS_7(t1, t2, t3, t4, t5, t6, t7) , v1, v2, v3, v4, v5, v6, v7
#define DISPATCH_VALS_8(t1, t2, t3, t4, t5, t6, t7, t8)                        \
  , v1, v2, v3, v4, v5, v6, v7, v8
#define DISPATCH_VALS_9(t1, t2, t3, t4, t5, t6, t7, t8, t9)                    \
  , v1, v2, v3, v4, v5, v6, v7, v8, v9
#define DISPATCH_VALS_10(t1, t2, t3, t4, t5, t6, t7, t8, t9, t10)              \
  , v1, v2, v3, v4, v5, v6, v7, v8, v9, v10
#define DISPATCH_VALS_11(t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11)         \
  , v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11
#define DISPATCH_VALS_12(t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12)    \
  , v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12
#define DISPATCH_VALS_N(_12, _11, _10, _9, _8, _7, _6, _5, _4, _3, _2, _1, _0, \
                        N, ...)                                                \
  DISPATCH_VALS##N
#define DISPATCH_VALS(...)                                                     \
  DISPATCH_VALS_N(_0, ##__VA_ARGS__, _12, _11, _10, _9, _8, _7, _6, _5, _4,    \
                  _3, _2, _1, _0)(__VA_ARGS__)

#define DEFINE_DISPATCH_TEMPLATE(CheckSuccess, FuncName, ExternLib, FuncType,  \
                                 ...)                                          \
  template <>                                                                  \
  ExternLib::RetType FuncName<CheckSuccess>(DISPATCH_ARGS(__VA_ARGS__)) {      \
    typedef typename ExternLib::RetType (*FuncType##_t)(__VA_ARGS__);          \
    return Dispatch<ExternLib>::exec<CheckSuccess, FuncType##_t>(              \
        FuncType##Dispatch DISPATCH_VALS(__VA_ARGS__));                        \
  }

// A separate macro so that FuncType is macro-expanded first, as in
// DEFINE_DISPATCH_TEMPLATE: cuda.h defines e.g. cuMemAlloc as cuMemAlloc_v2.
#define DEFINE_DISPATCH_ENTRY(ExternLib, FuncType)                             \
  static ::proton::DispatchEntry FuncType##Dispatch{                           \
      #FuncType, &::proton::Dispatch<ExternLib>::lookup};

#define DEFINE_DISPATCH(ExternLib, FuncName, FuncType, ...)                    \
  DEFINE_DISPATCH_ENTRY(ExternLib, FuncType)                                   \
  DEFINE_DISPATCH_TEMPLATE(true, FuncName, ExternLib, FuncType, __VA_ARGS__)   \
  DEFINE_DISPATCH_TEMPLATE(false, FuncName, ExternLib, FuncType, __VA_ARGS__)

namespace proton {

struct ExternLibBase {
  using RetType = int; // Generic type, can be overridden in derived structs
  static constexpr const char *name = "";    // Placeholder
  static constexpr const char *symbolName{}; // Placeholder
  static constexpr const char *pathEnv{};    // Placeholder
  static constexpr RetType success = 0;      // Placeholder
  ExternLibBase() = delete;
  ExternLibBase(const ExternLibBase &) = delete;
  ExternLibBase &operator=(const ExternLibBase &) = delete;
  static inline void *lib{nullptr};
};

// One function called through Dispatch. DEFINE_DISPATCH defines one per
// function and links it into a list at static initialization, so that
// resolveDispatch() can look them all up before the first call.
struct DispatchEntry {
  DispatchEntry(const char *symbol, bool (*lookup)(DispatchEntry &))
      : symbol(symbol), lookup(lookup), next(head()) {
    head() = this;
  }
  DispatchEntry(const DispatchEntry &) = delete;
  DispatchEntry &operator=(const DispatchEntry &) = delete;

  const char *const symbol;
  bool (*const lookup)(DispatchEntry &);
  DispatchEntry *const next;
  std::atomic<void *> fn{nullptr};
  // Set once dlsym ran on the loaded library, whether or not it found the
  // symbol, so a missing symbol is not looked up again.
  std::atomic<bool> looked{false};

  // Hidden: one list per shared object, even when another one in the process
  // (another copy of Proton) defines the same functions.
  __attribute__((visibility("hidden"))) static DispatchEntry *&head() {
    static DispatchEntry *first = nullptr;
    return first;
  }
};

template <typename ExternLib> class Dispatch {
public:
  Dispatch() = delete;

  static void init(const char *name, void **lib) {
    if (*lib == nullptr) {
      // If not found, try to load it from the default path
      auto dir =
          ExternLib::pathEnv == nullptr ? "" : getStrEnv(ExternLib::pathEnv);
      if (!dir.empty()) {
        auto fullPath = dir + "/" + name;
        *lib = dlopen(fullPath.c_str(), RTLD_LOCAL | RTLD_LAZY);
      } else {
        // Only if the default path is not set, we try to load it from the
        // system.
        // First reuse the existing handle
        *lib = dlopen(name, RTLD_NOLOAD);
        if (*lib == nullptr) {
          // If not found, try to load it from LD_LIBRARY_PATH
          *lib = dlopen(name, RTLD_LOCAL | RTLD_LAZY);
        }
      }
    }
    if (*lib == nullptr) {
      throw std::runtime_error("Could not load `" + std::string(name) + "`");
    }
  }

  static void check(typename ExternLib::RetType ret, const char *functionName) {
    if (ret != ExternLib::success) {
      throw std::runtime_error("Failed to execute " +
                               std::string(functionName) + " with error " +
                               std::to_string(ret));
    }
  }

  // Looks up entry's symbol, loading the library first as a call would.
  // Returns whether it was found; never throws.
  static bool lookup(DispatchEntry &entry) noexcept {
    if (!entry.looked.load(std::memory_order_acquire)) {
      try {
        init(ExternLib::name, &ExternLib::lib);
      } catch (...) {
        return false;
      }
      entry.fn.store(dlsym(ExternLib::lib, entry.symbol),
                     std::memory_order_release);
      entry.looked.store(true, std::memory_order_release);
    }
    return entry.fn.load(std::memory_order_acquire) != nullptr;
  }

  template <bool CheckSuccess, typename FnT, typename... Args>
  static typename ExternLib::RetType exec(DispatchEntry &entry, Args... args) {
    void *fn = entry.fn.load(std::memory_order_acquire);
    if (fn == nullptr) {
      if (!entry.looked.load(std::memory_order_acquire)) {
        init(ExternLib::name, &ExternLib::lib);
        lookup(entry);
        fn = entry.fn.load(std::memory_order_acquire);
      }
      if (fn == nullptr) {
        throw std::runtime_error("Failed to load " +
                                 std::string(ExternLib::name));
      }
    }
    auto ret = reinterpret_cast<FnT>(fn)(args...);
    if constexpr (CheckSuccess) {
      check(ret, entry.symbol);
    }
    return ret;
  }

  static std::string getLibPath() {
    if (ExternLib::lib == nullptr) {
      // Force initialization
      Dispatch<ExternLib>::init(ExternLib::name, &ExternLib::lib);
      if (ExternLib::lib == nullptr) {
        return "";
      }
    }
    if (ExternLib::lib != nullptr) {
      void *sym = dlsym(ExternLib::lib,
                        ExternLib::symbolName); // pick any known symbol
      Dl_info info;
      if (dladdr(sym, &info)) {
        return info.dli_fname;
      }
    }
    return "";
  }
};

// Looks up every function defined with DEFINE_DISPATCH in this shared object,
// loading each library as a first call would. dlopen and dlsym take the
// dynamic loader's lock, so a first call made from a callback that runs while
// another thread is inside dlopen can deadlock; after this, calls take no
// loader lock. Returns how many functions were not found: calls to those
// throw as before, and retry only if their library failed to load.
inline int resolveDispatch() {
  int missing = 0;
  for (DispatchEntry *e = DispatchEntry::head(); e != nullptr; e = e->next) {
    if (!e->lookup(*e))
      missing++;
  }
  return missing;
}

} // namespace proton

#endif // PROTON_DRIVER_DISPATCH_H_
