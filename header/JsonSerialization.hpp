#ifndef JSON_SERIALIZATION_HPP
#define JSON_SERIALIZATION_HPP

#include <nlohmann/json.hpp>

#include "Categories.hpp"
#include "Dashboard.hpp"
#include "DueDate.hpp"
#include "Folder.hpp"
#include "Task.hpp"
#include "Time.hpp"

void to_json(nlohmann::json& json, const DueDate& due_date);
void from_json(const nlohmann::json& json, DueDate& due_date);

void to_json(nlohmann::json& json, const Time& time);
void from_json(const nlohmann::json& json, Time& time);

void to_json(nlohmann::json& json, const Task& task);
void from_json(const nlohmann::json& json, Task& task);

void to_json(nlohmann::json& json, const Categories& categories);
void from_json(const nlohmann::json& json, Categories& categories);

void to_json(nlohmann::json& json, const Folder& folder);
void from_json(const nlohmann::json& json, Folder& folder);

void to_json(nlohmann::json& json, const Dashboard& dashboard);
void from_json(const nlohmann::json& json, Dashboard& dashboard);

#endif
