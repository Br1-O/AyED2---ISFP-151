#pragma once

#include "domain/events/DomainEventObserver.hpp"
#include "domain/ports/out/IMensaje.hpp"

#include <string>

std::string buildEventText(const DomainEvent& event);

class WhatsAppNotifier : public DomainEventObserver, public IMensaje {
public:
    void onEvent(const DomainEvent& event) override;

    void mensaje(const std::string& destinatario, const std::string& texto) override;
};

class InstagramNotifier : public DomainEventObserver, public IMensaje {
public:
    void onEvent(const DomainEvent& event) override;

    void mensaje(const std::string& destinatario, const std::string& texto) override;
};

class FacebookNotifier : public DomainEventObserver, public IMensaje {
public:
    void onEvent(const DomainEvent& event) override;

    void mensaje(const std::string& destinatario, const std::string& texto) override;
};
