/* 
 * File:   attrCache.h
 * Author: u
 *
 * Created on December 1, 2010, 10:42 PM
 */

#ifndef _ATTRCACHE_H
#define	_ATTRCACHE_H

#include <map>
#include <wx/wx.h>

class attrCache {
public:
    void clear();
    bool shouldUpdate(wxString attr, float value);
    void update(wxString attr, float value);

    static attrCache * getInstance();

    virtual ~attrCache();
private:
    attrCache();
    std::map<wxString, float> _cache;
    static attrCache * _instance;
};

#endif	/* _ATTRCACHE_H */

