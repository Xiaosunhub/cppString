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

// <CESL/Utility/observer.h> — observer Subject with RAII subscription tokens
#ifndef CESL_UTILITY_OBSERVER_H_
#define CESL_UTILITY_OBSERVER_H_

#include <CESL/Config.h>
#include <algorithm>
#include <functional>
#include <memory>
#include <CESL/String/cppString.h>

namespace CESL {
namespace utility {

template <class... Args>
class Subject {
public:
    using Callback = std::function<void(Args...)>;
    using Entry = std::pair<std::size_t, Callback>;
    struct Subscription {
        std::weak_ptr<std::vector<Entry>> registry;
        std::size_t id = 0;
        void unsubscribe()
        {
            if (auto r = registry.lock())
            {
                auto& v = *r;
                auto it = std::find_if(v.begin(), v.end(),
                    [&](const Entry& e) { return e.first == id; });
                if (it != v.end()) v.erase(it);
            }
        }
    };

    Subscription subscribe(Callback cb)
    {
        if (!cb) throw CESL::Invalid_Argument("utility: null observer");
        const std::size_t id = m_next_id++;
        m_observers->emplace_back(id, std::move(cb));
        return Subscription{m_observers, id};
    }
    void notify(Args... args) const
    {
        auto snapshot = *m_observers;
        for (auto& entry : snapshot) entry.second(args...);
    }
    std::size_t observer_count() const noexcept { return m_observers->size(); }
private:
    std::shared_ptr<std::vector<Entry>> m_observers =
        std::make_shared<std::vector<Entry>>();
    std::size_t m_next_id = 1;
};

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_OBSERVER_H_
