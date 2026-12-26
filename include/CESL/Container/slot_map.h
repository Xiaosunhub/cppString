// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

// <CESL/Container/slot_map.h> — slot map with stable handles and generation checking
#ifndef CESL_CONTAINER_SLOT_MAP_H_
#define CESL_CONTAINER_SLOT_MAP_H_

#include <CESL/Config.h>
#include <vector>
#include <cstdint>
#include <utility>

namespace CESL {
namespace containers {

struct slot_key {
    std::uint32_t index = 0;
    std::uint32_t generation = 0;
    bool operator==(const slot_key&) const noexcept = default;
};

template <class T>
class slot_map {
public:
    slot_key insert(T value)
    {
        std::uint32_t index;
        if (!m_free.empty())
        {
            index = m_free.back();
            m_free.pop_back();
            auto& slot = m_slots[index];
            slot.generation += 1;
            slot.value = std::move(value);
            slot.alive = true;
        }
        else
        {
            index = static_cast<std::uint32_t>(m_slots.size());
            m_slots.push_back(slot{1, std::move(value), true});
        }
        return slot_key{index, m_slots[index].generation};
    }

    T* find(slot_key key) noexcept
    {
        if (key.index >= m_slots.size()) return nullptr;
        auto& s = m_slots[key.index];
        if (!s.alive || s.generation != key.generation) return nullptr;
        return &s.value;
    }
    const T* find(slot_key key) const noexcept
    { return const_cast<slot_map*>(this)->find(key); }

    bool erase(slot_key key)
    {
        if (!find(key)) return false;
        auto& s = m_slots[key.index];
        s.alive = false;
        s.value = T{};
        m_free.push_back(key.index);
        return true;
    }

    std::size_t size() const noexcept { return m_slots.size() - m_free.size(); }
    void clear() noexcept { m_slots.clear(); m_free.clear(); }

private:
    struct slot { std::uint32_t generation; T value; bool alive; };
    std::vector<slot> m_slots;
    std::vector<std::uint32_t> m_free;
};

} // namespace containers
} // namespace CESL

#endif // CESL_CONTAINER_SLOT_MAP_H_
