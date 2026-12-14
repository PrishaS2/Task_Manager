#include <iostream>
#include <string>

#include <httplib.h>
#include <nlohmann/json.hpp>

#include "JsonSerialization.hpp"
#include "UserStorage.hpp"

using nlohmann::json;

namespace {

void send_error(httplib::Response& response, int status, const std::string& message) {
    response.status = status;
    response.set_content(json{{"error", message}}.dump(), "application/json");
}

void send_json(httplib::Response& response, const json& body, int status = 200) {
    response.status = status;
    response.set_content(body.dump(), "application/json");
}

bool parse_body(const httplib::Request& request, httplib::Response& response,
                json& body) {
    try {
        body = json::parse(request.body);
    } catch (const json::parse_error&) {
        send_error(response, 400, "Request body must be valid JSON.");
        return false;
    }
    if (!body.is_object()) {
        send_error(response, 400, "Request body must be a JSON object.");
        return false;
    }
    return true;
}

bool string_field(const json& body, const std::string& name, std::string& value,
                  httplib::Response& response, bool required = true) {
    if (!body.contains(name)) {
        if (required) {
            send_error(response, 400, "Missing required field: " + name);
            return false;
        }
        value.clear();
        return true;
    }
    if (!body.at(name).is_string()) {
        send_error(response, 400, "Field must be a string: " + name);
        return false;
    }
    value = body.at(name).get<std::string>();
    return true;
}

bool integer_field(const json& body, const std::string& name, int& value,
                   httplib::Response& response) {
    if (!body.contains(name) || !body.at(name).is_number_integer()) {
        send_error(response, 400, "Field must be an integer: " + name);
        return false;
    }
    value = body.at(name).get<int>();
    return true;
}

bool valid_date(int date) {
    const int year = date / 10000;
    const int month = (date / 100) % 100;
    const int day = date % 100;
    if (year < 1 || month < 1 || month > 12) {
        return false;
    }
    static const int days_per_month[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    int last_day = days_per_month[month - 1];
    const bool leap_year = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    if (month == 2 && leap_year) {
        last_day = 29;
    }
    return day >= 1 && day <= last_day;
}

bool active_email(const httplib::Request& request, httplib::Response& response,
                  std::string& email) {
    if (!request.has_header("X-User-Email")) {
        send_error(response, 401, "Log in before accessing the dashboard.");
        return false;
    }
    email = request.get_header_value("X-User-Email");
    if (email.empty()) {
        send_error(response, 401, "Log in before accessing the dashboard.");
        return false;
    }
    return true;
}

int storage_error_status(const std::string& error) {
    if (error == "Log in before accessing the dashboard.") {
        return 401;
    }
    if (error.find("Could not") != std::string::npos) {
        return 500;
    }
    if (error.find("already exists") != std::string::npos) {
        return 409;
    }
    return 400;
}

template <typename Operation>
bool storage_result(httplib::Response& response, Operation&& operation,
                    const std::string& error) {
    if (!operation()) {
        send_error(response, storage_error_status(error), error);
        return false;
    }
    return true;
}

bool valid_color(const std::string& color) {
    if (color.size() != 7 || color.front() != '#') {
        return false;
    }
    for (size_t i = 1; i < color.size(); ++i) {
        const char ch = color[i];
        if (!((ch >= '0' && ch <= '9') ||
              (ch >= 'a' && ch <= 'f') ||
              (ch >= 'A' && ch <= 'F'))) {
            return false;
        }
    }
    return true;
}

} // namespace

int main() {
    UserStorage storage;
    httplib::Server server;

    server.set_mount_point("/", "./www");

    server.Post("/api/register", [&](const httplib::Request& request,
                                     httplib::Response& response) {
        json body;
        std::string name, email, password, error;
        if (!parse_body(request, response, body) ||
            !string_field(body, "name", name, response) ||
            !string_field(body, "email", email, response) ||
            !string_field(body, "password", password, response)) {
            return;
        }
        if (!storage_result(response, [&] {
                return storage.register_user(name, email, password, error);
            }, error)) {
            return;
        }
        send_json(response, json{{"success", true}}, 201);
    });

    server.Post("/api/login", [&](const httplib::Request& request,
                                  httplib::Response& response) {
        json body;
        std::string email, password, error;
        if (!parse_body(request, response, body) ||
            !string_field(body, "email", email, response) ||
            !string_field(body, "password", password, response)) {
            return;
        }
        if (!storage_result(response, [&] {
                return storage.login_user(email, password, error);
            }, error)) {
            return;
        }
        json dashboard;
        if (!storage_result(response, [&] {
                return storage.get_dashboard(email, dashboard, error);
            }, error)) {
            return;
        }
        send_json(response, json{{"success", true}, {"dashboard", dashboard}});
    });

    server.Get("/api/dashboard", [&](const httplib::Request& request,
                                     httplib::Response& response) {
        std::string email, error;
        if (!active_email(request, response, email)) {
            return;
        }
        json dashboard;
        if (!storage_result(response, [&] {
                return storage.get_dashboard(email, dashboard, error);
            }, error)) {
            return;
        }
        send_json(response, dashboard);
    });

    server.Post("/api/tasks", [&](const httplib::Request& request,
                                  httplib::Response& response) {
        json body;
        std::string topic, note, folder_name, category_name, email, error;
        int rank = 0, due_date = 0, duration_choice = 0;
        if (!parse_body(request, response, body) ||
            !string_field(body, "topic", topic, response) ||
            !integer_field(body, "rank", rank, response) ||
            !integer_field(body, "dueDate", due_date, response) ||
            !integer_field(body, "durationChoice", duration_choice, response) ||
            !string_field(body, "note", note, response, false) ||
            !string_field(body, "folderName", folder_name, response, false) ||
            !string_field(body, "categoryName", category_name, response, false) ||
            !active_email(request, response, email)) {
            return;
        }
        if (topic.empty()) {
            send_error(response, 400, "Task topic cannot be empty.");
            return;
        }
        if (!valid_date(due_date)) {
            send_error(response, 400, "dueDate must be a valid YYYYMMDD date.");
            return;
        }
        if (duration_choice < 1 || duration_choice > 4) {
            send_error(response, 400, "durationChoice must be between 1 and 4.");
            return;
        }

        Task task(topic, rank);
        task.get_duedate_obj().add_duedate(due_date);
        task.get_time_obj().pick_duration(duration_choice);
        if (!note.empty()) {
            task.add_note(note);
        }
        task.set_folder_name(folder_name);
        task.set_category_name(category_name);
        if (!storage_result(response, [&] {
                return storage.add_task(email, task, error);
            }, error)) {
            return;
        }

        json dashboard;
        if (!storage_result(response, [&] {
                return storage.get_dashboard(email, dashboard, error);
            }, error)) {
            return;
        }
        send_json(response, dashboard, 201);
    });

    server.Post("/api/tasks/subtask", [&](const httplib::Request& request,
                                          httplib::Response& response) {
        json body;
        std::string parent_topic, subtask_topic, email, error;
        if (!parse_body(request, response, body) ||
            !string_field(body, "parentTopic", parent_topic, response) ||
            !string_field(body, "subtaskTopic", subtask_topic, response) ||
            !active_email(request, response, email)) {
            return;
        }
        if (!storage_result(response, [&] {
                return storage.add_subtask(email, parent_topic, subtask_topic, error);
            }, error)) {
            return;
        }
        send_json(response, json{{"success", true}});
    });

    server.Post("/api/tasks/note", [&](const httplib::Request& request,
                                       httplib::Response& response) {
        json body;
        std::string topic, note, email, error;
        if (!parse_body(request, response, body) ||
            !string_field(body, "topic", topic, response) ||
            !string_field(body, "note", note, response) ||
            !active_email(request, response, email)) {
            return;
        }
        if (!storage_result(response, [&] {
                return storage.set_task_note(email, topic, note, error);
            }, error)) {
            return;
        }
        send_json(response, json{{"success", true}});
    });

    server.Delete("/api/tasks", [&](const httplib::Request& request,
                                    httplib::Response& response) {
        json body;
        std::string topic, email, error;
        if (!parse_body(request, response, body) ||
            !string_field(body, "topic", topic, response) ||
            !active_email(request, response, email)) {
            return;
        }
        if (!storage_result(response, [&] {
                return storage.remove_task(email, topic, error);
            }, error)) {
            return;
        }
        json dashboard;
        if (!storage_result(response, [&] {
                return storage.get_dashboard(email, dashboard, error);
            }, error)) {
            return;
        }
        send_json(response, dashboard);
    });

    server.Post("/api/folders", [&](const httplib::Request& request,
                                    httplib::Response& response) {
        json body;
        std::string name, email, error;
        if (!parse_body(request, response, body) ||
            !string_field(body, "name", name, response) ||
            !active_email(request, response, email)) {
            return;
        }
        if (!storage_result(response, [&] {
                return storage.add_folder(email, name, error);
            }, error)) {
            return;
        }
        json dashboard;
        if (!storage_result(response, [&] {
                return storage.get_dashboard(email, dashboard, error);
            }, error)) {
            return;
        }
        send_json(response, dashboard, 201);
    });

    server.Delete("/api/folders", [&](const httplib::Request& request,
                                      httplib::Response& response) {
        json body;
        std::string name, email, error;
        if (!parse_body(request, response, body) ||
            !string_field(body, "name", name, response) ||
            !active_email(request, response, email)) {
            return;
        }
        if (!storage_result(response, [&] {
                return storage.remove_folder(email, name, error);
            }, error)) {
            return;
        }
        json dashboard;
        if (!storage_result(response, [&] {
                return storage.get_dashboard(email, dashboard, error);
            }, error)) {
            return;
        }
        send_json(response, dashboard);
    });

    server.Post("/api/categories", [&](const httplib::Request& request,
                                       httplib::Response& response) {
        json body;
        std::string folder_name, category_name, color, email, error;
        if (!parse_body(request, response, body) ||
            !string_field(body, "folderName", folder_name, response) ||
            !string_field(body, "categoryName", category_name, response) ||
            !string_field(body, "color", color, response) ||
            !active_email(request, response, email)) {
            return;
        }
        if (!valid_color(color)) {
            send_error(response, 400, "color must be a six-digit hexadecimal color.");
            return;
        }
        if (!storage_result(response, [&] {
                return storage.add_category(email, folder_name, category_name, color, error);
            }, error)) {
            return;
        }
        json dashboard;
        if (!storage_result(response, [&] {
                return storage.get_dashboard(email, dashboard, error);
            }, error)) {
            return;
        }
        send_json(response, dashboard, 201);
    });

    server.Delete("/api/categories", [&](const httplib::Request& request,
                                         httplib::Response& response) {
        json body;
        std::string folder_name, category_name, email, error;
        if (!parse_body(request, response, body) ||
            !string_field(body, "folderName", folder_name, response) ||
            !string_field(body, "categoryName", category_name, response) ||
            !active_email(request, response, email)) {
            return;
        }
        if (!storage_result(response, [&] {
                return storage.remove_category(email, folder_name, category_name, error);
            }, error)) {
            return;
        }
        json dashboard;
        if (!storage_result(response, [&] {
                return storage.get_dashboard(email, dashboard, error);
            }, error)) {
            return;
        }
        send_json(response, dashboard);
    });

    server.set_exception_handler([](const httplib::Request&, httplib::Response& response,
                                    std::exception_ptr exception) {
        try {
            if (exception) {
                std::rethrow_exception(exception);
            }
        } catch (const std::exception& error) {
            send_error(response, 500, std::string("Internal server error: ") + error.what());
        }
    });

    std::cout << "Task Manager web app listening on http://localhost:8080\n";
    if (!server.listen("0.0.0.0", 8080)) {
        std::cerr << "Could not start HTTP server on 0.0.0.0:8080\n";
        return 1;
    }
    return 0;
}
