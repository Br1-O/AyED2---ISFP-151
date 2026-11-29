#pragma once

#include <string>

class CatalogItem {
public:
    CatalogItem(std::string id, std::string name);

    virtual ~CatalogItem();

    const std::string& getId() const;

    const std::string& getName() const;

    void setName(std::string name);

    virtual std::string getDescription() const = 0;

    virtual void deactivate();

    bool isActive() const;

protected:
    std::string id_;
    std::string name_;
    bool active_;
};
