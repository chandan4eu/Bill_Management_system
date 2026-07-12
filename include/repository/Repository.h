#pragma once

#include <memory>
#include <unordered_map>
#include <vector>
#include <stdexcept>
#include <type_traits>
#include "../interfaces/IEntity.h"

template <typename T>
class Repository
{
     static_assert(std::is_base_of_v<IEntity, T>,
                  "Repository<T>: T must inherit from IEntity");
private:
    std::unordered_map<int, std::shared_ptr<T>> storage;

public:
    Repository() = default;

    void add(const std::shared_ptr<T>& item);

    std::shared_ptr<T> get(int id) const;

    bool contains(int id) const;

    void remove(int id);

    std::vector<std::shared_ptr<T>> getAll() const;

    void clear();

    std::size_t size() const;
};

template<typename T>
void Repository<T>::add(const std::shared_ptr<T>& item)
{
    storage[item->getId()] = item;
}



template<typename T>
std::shared_ptr<T> Repository<T>::get(int id) const
{
    auto it = storage.find(id);

    if(it == storage.end())
        throw std::runtime_error("Item not found.");

    return it->second;
}

template<typename T>
void Repository<T>::remove(int id)
{
    storage.erase(id);
}

template<typename T>
std::vector<std::shared_ptr<T>> Repository<T>::getAll() const
{
    std::vector<std::shared_ptr<T>> items;

    for(const auto& pair : storage)
    {
        items.push_back(pair.second);
    }

    return items;
}

template<typename T>
void Repository<T>::clear()
{
    storage.clear();
}


template<typename T>
std::size_t Repository<T>::size() const
{
    return storage.size();
}

template<typename T>
bool Repository<T>::contains(int id) const
{
    return storage.find(id) != storage.end();
}