#pragma once

#include "core/types.h"
#include <string>
#include <vector>
#include <map>
#include <memory>

namespace omniagent::router {

struct RoutingCandidate {
    std::string provider_id;
    std::string model;
    double weight = 1.0;
};

class Strategy {
public:
    virtual ~Strategy() = default;
    virtual std::vector<RoutingCandidate> select(
        const std::vector<providers::ProviderEntry>& providers,
        const std::string& current_provider = {}) const = 0;
    virtual std::string name() const = 0;
};

class PriorityStrategy : public Strategy {
public:
    std::vector<RoutingCandidate> select(
        const std::vector<providers::ProviderEntry>& providers,
        const std::string& current_provider = {}) const override;
    std::string name() const override { return "priority"; }
};

class RoundRobinStrategy : public Strategy {
public:
    std::vector<RoutingCandidate> select(
        const std::vector<providers::ProviderEntry>& providers,
        const std::string& current_provider = {}) const override;
    std::string name() const override { return "round_robin"; }

private:
    mutable size_t index_ = 0;
};

class LowestCostStrategy : public Strategy {
public:
    std::vector<RoutingCandidate> select(
        const std::vector<providers::ProviderEntry>& providers,
        const std::string& current_provider = {}) const override;
    std::string name() const override { return "lowest_cost"; }
};

class FreeFirstStrategy : public Strategy {
public:
    std::vector<RoutingCandidate> select(
        const std::vector<providers::ProviderEntry>& providers,
        const std::string& current_provider = {}) const override;
    std::string name() const override { return "free_first"; }
};

std::unique_ptr<Strategy> make_strategy(const std::string& name);

} // namespace omniagent::router
