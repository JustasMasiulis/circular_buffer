#pragma once

struct move_only_trivial {
    int value;
    move_only_trivial() = default;
    explicit move_only_trivial(int v) : value(v) {}
    move_only_trivial(const move_only_trivial&)            = delete;
    move_only_trivial& operator=(const move_only_trivial&) = delete;
    move_only_trivial(move_only_trivial&&)                 = default;
    move_only_trivial& operator=(move_only_trivial&&)      = default;
};

struct copy_only_trivial {
    int value;
    copy_only_trivial() = default;
    explicit copy_only_trivial(int v) : value(v) {}
    copy_only_trivial(const copy_only_trivial&)            = default;
    copy_only_trivial& operator=(const copy_only_trivial&) = default;
    copy_only_trivial(copy_only_trivial&&)                 = delete;
    copy_only_trivial& operator=(copy_only_trivial&&)      = delete;
};
