#pragma once

#include <string>

class IMensaje {
public:
    virtual ~IMensaje() = default;

    virtual void mensaje(const std::string& destinatario, const std::string& texto) = 0;
};
