#include "vole/Simulator.h"
#include "vole/ProgramLoader.h"
#include <algorithm>

namespace vole {
Simulator::Simulator() : memory_(screen_), cpu_(memory_) {}
void Simulator::loadProgram(const std::string& path, int startAddress) {
    try {
        auto candidate = ProgramLoader::loadFromFile(path);
        ProgramLoader::validatePlacement(candidate, startAddress);
        // Only change machine state after the complete file has passed validation.
        memory_.clear(); screen_.clear(); cpu_.reset(startAddress);
        ProgramLoader::loadIntoMemory(candidate, memory_, startAddress);
        loaded_ = candidate; start_ = startAddress;
        lastError_.clear(); status_ = Status::Ready;
    } catch (const std::exception& e) {
        lastError_ = e.what();
        throw;
    }
}
void Simulator::setRegister(int index, int value) {
    cpu_.registers().write(index, static_cast<Byte>(value & 0xFF));
}
void Simulator::setMemoryCell(int address, int value) {
    memory_.write(address, static_cast<Byte>(value & 0xFF));
}
Status Simulator::step() {
    if (status_ != Status::Ready && status_ != Status::Paused) return status_;
    try {
        cpu_.step();
        status_ = cpu_.halted() ? Status::Halted : Status::Paused;
    } catch (const std::exception& e) {
        lastError_ = e.what(); status_ = Status::Error;
    }
    return status_;
}
Status Simulator::run() {
    if (status_ != Status::Ready && status_ != Status::Paused) return status_;
    status_ = Status::Ready;
    for (int i = 0; i < maxSteps_ && status_ == Status::Ready; ++i) {
        try {
            cpu_.step();
            if (cpu_.halted()) status_ = Status::Halted;
        } catch (const std::exception& e) {
            lastError_ = e.what(); status_ = Status::Error;
        }
    }
    if (status_ == Status::Ready) status_ = Status::Paused;
    return status_;
}
void Simulator::reset() {
    if (loaded_.empty()) { status_ = Status::NoProgram; return; }
    memory_.clear(); screen_.clear(); cpu_.reset(start_);
    ProgramLoader::loadIntoMemory(loaded_, memory_, start_);
    lastError_.clear(); status_ = Status::Ready;
}
Status Simulator::status() const { return status_; }
std::string Simulator::lastError() const { return lastError_; }
int Simulator::pc() const { return cpu_.pc(); }
Word Simulator::ir() const { return cpu_.ir(); }
const std::array<Byte, REGISTER_COUNT>& Simulator::registers() const { return cpu_.registers().all(); }
const std::array<Byte, MEMORY_SIZE>& Simulator::memory() const { return memory_.cells(); }
std::string Simulator::screenOutput() const { return screen_.toHexString(); }
void Simulator::setMaxSteps(int n) { maxSteps_ = std::max(1, n); }
}
