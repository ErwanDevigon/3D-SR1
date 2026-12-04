/* 
 * File:   attrCache.cpp
 * Author: u
 * 
 * Created on December 1, 2010, 10:42 PM
 */

#include "attrCache.h"

#include <limits>


attrCache * attrCache::_instance = NULL;

attrCache::attrCache() {
}


attrCache::~attrCache() {
}

void attrCache::clear() {
    _cache.clear();
}

bool attrCache::shouldUpdate(wxString attr, float value) {
    bool result = true;

    if (_cache.find(attr) != _cache.end())
        result = value  > _cache[attr] + std::numeric_limits<float>::epsilon() || _cache[attr] - std::numeric_limits<float>::epsilon() > value;

    return result;
}

attrCache * attrCache::getInstance() {
    if (_instance == NULL)
        _instance = new attrCache();

    return _instance;
}

void attrCache::update(wxString attr, float value) {
    _cache[attr] = value;
}


