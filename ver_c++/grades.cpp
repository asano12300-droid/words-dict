// 先に標準ライブラリをグローバル空間で読み込む
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <unordered_map>

namespace g1_ns {
#include "grades/grade_1.hpp"
}
namespace gpre1_ns {
#include "grades/grade_pre1.hpp"
}
namespace g2_ns {
#include "grades/grade_2.hpp"
}
namespace gpre2_ns {
#include "grades/grade_pre2.hpp"
}

#include "commands/add.hpp"

namespace {
template <typename T>
WordData convert(const T& src) {
    return WordData{src.creatingDate, src.updatingDate, src.words};
}
}  // namespace

WordData grade_1() { return convert(g1_ns::grade_1()); }
WordData grade_pre1() { return convert(gpre1_ns::grade_pre1()); }
WordData grade_2() { return convert(g2_ns::grade_2()); }
WordData grade_pre2() { return convert(gpre2_ns::grade_pre2()); }
