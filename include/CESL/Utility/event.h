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

// <CESL/Utility/event.h> — simple synchronous event bus
#ifndef CESL_UTILITY_EVENT_H_
#define CESL_UTILITY_EVENT_H_

#include <CESL/Utility/observer.h>
#include <unordered_map>
#include <string>
#include <typeindex>

namespace CESL {
namespace utility {

class EventBus {
public:
    template <class Event>
    void listen(std::function<void(const Event&)> handler)
    {
        auto& slot = m_handlers[std::type_index(typeid(Event))];
        slot.push_back([fn = std::move(handler)](const void* data) {
            fn(*static_cast<const Event*>(data));
        });
    }
    template <class Event>
    std::size_t emit(const Event& event)
    {
        auto it = m_handlers.find(std::type_index(typeid(Event)));
        if (it == m_handlers.end()) return 0;
        auto snapshot = it->second;
        for (auto& fn : snapshot) fn(&event);
        return snapshot.size();
    }
    void clear() noexcept { m_handlers.clear(); }
private:
    std::unordered_map<std::type_index,
        std::vector<std::function<void(const void*)>>> m_handlers;
};

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_EVENT_H_
