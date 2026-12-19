#include "TestFramework.h"

int main(int argc, char** argv) {
    const std::string prefix = argc > 1 ? argv[1] : "";
    return tf::runAll(prefix);
}
