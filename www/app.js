const authView = document.querySelector("#auth-view");
const plannerView = document.querySelector("#planner-view");
const authForm = document.querySelector("#auth-form");
const authError = document.querySelector("#auth-error");
const taskDialog = document.querySelector("#task-dialog");
const categoryDialog = document.querySelector("#category-dialog");
const state = {
  email: localStorage.getItem("taskManagerEmail") || "",
  dashboard: null,
  registering: false,
  folder: "",
  category: "",
  calendarMonth: new Date(new Date().getFullYear(), new Date().getMonth(), 1),
  calendarDate: "",
  openNotes: new Set(),
  openSubtasks: new Set()
};

function escapeHtml(value) {
  return String(value ?? "").replace(/[&<>"']/g, (character) => ({
    "&": "&amp;",
    "<": "&lt;",
    ">": "&gt;",
    '"': "&quot;",
    "'": "&#39;"
  })[character]);
}

function safeColor(value) {
  return /^#[0-9a-f]{6}$/i.test(value || "") ? value : "#6c8cff";
}

async function api(path, options = {}) {
  const headers = { "Content-Type": "application/json" };
  if (state.email) {
    headers["X-User-Email"] = state.email;
  }
  const response = await fetch(path, {
    ...options,
    headers: { ...headers, ...(options.headers || {}) }
  });
  let result;
  try {
    result = await response.json();
  } catch {
    throw new Error("The server returned an unreadable response.");
  }
  if (!response.ok) {
    throw new Error(result.error || `Request failed (${response.status}).`);
  }
  return result;
}

function showToast(message) {
  const toast = document.querySelector("#toast");
  toast.textContent = message;
  toast.classList.add("visible");
  window.clearTimeout(showToast.timeout);
  showToast.timeout = window.setTimeout(() => toast.classList.remove("visible"), 2600);
}

function showAuth(message = "") {
  authView.hidden = false;
  plannerView.hidden = true;
  authError.textContent = message;
}

function showPlanner(dashboard) {
  state.dashboard = dashboard;
  authView.hidden = true;
  plannerView.hidden = false;
  document.querySelector("#account-email").textContent = state.email;
  render();
}

function setAuthMode(registering) {
  state.registering = registering;
  document.querySelector("#auth-title").textContent = registering ? "Create your account" : "Welcome back";
  document.querySelector("#auth-description").textContent = registering
    ? "A calmer place to keep everything moving."
    : "Log in to pick up where you left off.";
  document.querySelector("#name-field").hidden = !registering;
  document.querySelector("#auth-name").required = registering;
  document.querySelector("#auth-password").autocomplete = registering ? "new-password" : "current-password";
  document.querySelector("#auth-submit").textContent = registering ? "Create Account" : "Log In";
  document.querySelector("#auth-switch-copy").textContent = registering ? "Already have an account?" : "New here?";
  document.querySelector("#auth-toggle").textContent = registering ? "Log In" : "Create Account";
  authError.textContent = "";
}

async function loadDashboard() {
  const dashboard = await api("/api/dashboard");
  showPlanner(dashboard);
}

authForm.addEventListener("submit", async (event) => {
  event.preventDefault();
  authError.textContent = "";
  const name = document.querySelector("#auth-name").value.trim();
  const email = document.querySelector("#auth-email").value.trim();
  const password = document.querySelector("#auth-password").value;
  try {
    if (state.registering) {
      await api("/api/register", {
        method: "POST",
        body: JSON.stringify({ name, email, password })
      });
    }
    state.email = email;
    const result = await api("/api/login", {
      method: "POST",
      body: JSON.stringify({ email, password })
    });
    localStorage.setItem("taskManagerEmail", email);
    state.folder = "";
    state.category = "";
    showPlanner(result.dashboard);
  } catch (error) {
    state.email = "";
    authError.textContent = error.message;
  }
});

document.querySelector("#auth-toggle").addEventListener("click", () => {
  setAuthMode(!state.registering);
});

document.querySelector("#logout-button").addEventListener("click", () => {
  localStorage.removeItem("taskManagerEmail");
  state.email = "";
  state.dashboard = null;
  state.folder = "";
  state.category = "";
  state.calendarDate = "";
  setAuthMode(false);
  showAuth();
});

document.querySelector(".brand").addEventListener("click", (event) => {
  event.preventDefault();
  state.folder = "";
  state.category = "";
  render();
});

document.querySelector("#back-button").addEventListener("click", () => {
  state.folder = "";
  state.category = "";
  render();
});

function folderTasks(folderName) {
  return state.dashboard.tasks.filter((task) => (task.folder_name || "") === folderName);
}

function renderFolders() {
  const folders = state.dashboard.folders || [];
  const folderGrid = document.querySelector("#folder-grid");
  const categorySection = document.querySelector("#category-section");
  const activeFolder = folders.find((folder) => folder.name === state.folder);
  const inFolder = Boolean(activeFolder);
  document.querySelector("#back-button").hidden = !inFolder;
  document.querySelector("#page-title").textContent = inFolder ? activeFolder.name : "Your dashboard";
  document.querySelector("#folder-section-title").textContent = inFolder ? activeFolder.name : "Folders";
  document.querySelector("#add-folder-button").hidden = inFolder;
  folderGrid.hidden = inFolder;
  categorySection.hidden = !inFolder;

  folderGrid.innerHTML = folders.map((folder, index) => {
    const count = folderTasks(folder.name).length;
    const categories = (folder.categories?.items || folder.categories || []).length;
    return `<article class="folder-card">
      <button class="folder-open" type="button" data-open-folder="${escapeHtml(folder.name)}">
      <span class="folder-icon" aria-hidden="true">${index === 0 ? "▤" : "◷"}</span>
      <strong>${escapeHtml(folder.name)}</strong>
      <small>${count} ${count === 1 ? "task" : "tasks"} · ${categories} ${categories === 1 ? "category" : "categories"}</small>
      </button>
      <button class="folder-add-category" type="button" data-add-category="${escapeHtml(folder.name)}" aria-label="Add category to ${escapeHtml(folder.name)}">＋</button>
      <button class="folder-remove" type="button" data-remove-folder="${escapeHtml(folder.name)}">Remove</button>
    </article>`;
  }).join("") || `<div class="empty-state">No folders yet. Add one to create a space.</div>`;

  if (!activeFolder) {
    return;
  }

  const categories = activeFolder.categories?.items || activeFolder.categories || [];
  const categoryList = document.querySelector("#category-list");
  const allActive = !state.category;
  categoryList.innerHTML = `<div class="category-chip ${allActive ? "active" : ""}">
      <button class="category-select" type="button" data-category="" style="border:0;background:transparent;color:inherit;font:inherit">All tasks</button>
    </div>` + categories.map((item) => {
    const category = typeof item === "string" ? { name: item, color: "#6c8cff" } : item;
    const color = safeColor(category.color);
    return `<div class="category-chip ${state.category === category.name ? "active" : ""}">
      <span class="category-dot" style="background:${color}"></span>
      <button class="category-select" type="button" data-category="${escapeHtml(category.name)}" style="border:0;background:transparent;color:inherit;font:inherit">${escapeHtml(category.name)}</button>
      <button class="category-delete" type="button" data-delete-category="${escapeHtml(category.name)}" aria-label="Delete ${escapeHtml(category.name)}">×</button>
    </div>`;
  }).join("");
}

function dateNumber(dateString) {
  return Number(dateString.replaceAll("-", ""));
}

function formatDueDate(value) {
  const text = String(value || "");
  if (text.length !== 8) {
    return "No due date";
  }
  const date = new Date(Number(text.slice(0, 4)), Number(text.slice(4, 6)) - 1, Number(text.slice(6, 8)));
  return date.toLocaleDateString(undefined, { month: "short", day: "numeric", year: "numeric" });
}

function daysRemaining(value) {
  const text = String(value || "");
  if (text.length !== 8) {
    return "";
  }
  const due = new Date(Number(text.slice(0, 4)), Number(text.slice(4, 6)) - 1, Number(text.slice(6, 8)));
  const today = new Date();
  today.setHours(0, 0, 0, 0);
  due.setHours(0, 0, 0, 0);
  const days = Math.round((due - today) / 86400000);
  if (days < 0) return `${Math.abs(days)} ${Math.abs(days) === 1 ? "day" : "days"} overdue`;
  if (days === 0) return "Due today";
  return `${days} days left`;
}

function priorityClass(task) {
  const rank = Number(task.time_info?.rank || 0);
  const priority = rank <= 1 ? 3 : rank === 2 ? 2 : 1;
  return priority === 3 ? "priority-high" : priority === 2 ? "priority-medium" : "priority-low";
}

function priorityLabel(task) {
  const rank = Number(task.time_info?.rank || 0);
  return rank <= 1 ? "High priority" : rank === 2 ? "Medium priority" : "Low priority";
}

function visibleTasks() {
  let tasks = state.dashboard.tasks || [];
  if (state.folder) {
    tasks = tasks.filter((task) => (task.folder_name || "") === state.folder);
  }
  if (state.category) {
    tasks = tasks.filter((task) => task.category_name === state.category);
  }
  if (state.calendarDate) {
    tasks = tasks.filter((task) => Number(task.due_date) === dateNumber(state.calendarDate));
  }
  return tasks;
}

function renderTasks() {
  const tasks = visibleTasks();
  const taskList = document.querySelector("#task-list");
  document.querySelector("#task-count").textContent = `${tasks.length} ${tasks.length === 1 ? "task" : "tasks"}`;
  document.querySelector("#task-section-title").textContent = state.folder ? "Folder tasks" : "Task overview";
  const filters = [];
  if (state.category) filters.push(state.category);
  if (state.calendarDate) filters.push(new Date(`${state.calendarDate}T00:00:00`).toLocaleDateString(undefined, { month: "short", day: "numeric" }));
  document.querySelector("#task-filter-copy").textContent = filters.length ? `Filtered by ${filters.join(" · ")}` : "";

  if (!tasks.length) {
    taskList.innerHTML = `<div class="empty-state">${state.calendarDate ? "No tasks due on this date." : "Nothing on your list yet. Add a task when you're ready."}</div>`;
    return;
  }

  taskList.innerHTML = tasks.map((task) => {
    const topic = escapeHtml(task.topic);
    const noteOpen = state.openNotes.has(task.topic);
    const subtasksOpen = state.openSubtasks.has(task.topic);
    const date = Number(task.due_date || 0);
    const folder = state.dashboard.folders.find((item) => item.name === task.folder_name);
    const category = folder && (folder.categories?.items || folder.categories || [])
      .map((item) => typeof item === "string" ? { name: item, color: "#6c8cff" } : item)
      .find((item) => item.name === task.category_name);
    const categoryColor = category ? safeColor(category.color) : "";
    const duration = Number(task.time_info?.duration_minutes || 0);
    const meta = [
      date ? `${formatDueDate(date)} · ${daysRemaining(date)}` : "No due date",
      duration ? `${duration} min` : "",
      task.folder_name || "",
      priorityLabel(task)
    ].filter(Boolean);
    const subtasks = task.sub_tasks || [];
    return `<article class="task-card ${priorityClass(task)}">
      <div class="task-main">
        <div>
          <h3>${topic}</h3>
          <div class="task-meta">${meta.map((item) => `<span class="task-label">${escapeHtml(item)}</span>`).join("")}
            ${categoryColor ? `<span class="task-label"><span class="category-dot" style="background:${categoryColor}"></span>${escapeHtml(task.category_name)}</span>` : ""}
          </div>
        </div>
        <div class="task-actions">
          <button class="note-toggle" type="button" data-note="${topic}" aria-label="${noteOpen ? "Hide" : "View or edit"} note">${noteOpen ? "▼" : "▶"}</button>
          <button class="note-toggle" type="button" data-subtasks="${topic}" aria-label="${subtasksOpen ? "Hide" : "Show"} subtasks">${subtasksOpen ? "▾" : "⌄"}</button>
          <button class="task-delete" type="button" data-delete-task="${topic}" aria-label="Delete task">×</button>
        </div>
      </div>
      ${noteOpen ? `<textarea class="task-note" data-note-editor="${topic}" aria-label="Task note">${escapeHtml(task.note || "")}</textarea><button class="button button-quiet note-save" data-save-note="${topic}" type="button">Save note</button>` : ""}
      ${subtasksOpen ? `<div class="subtasks">
        <ul class="subtask-list">${subtasks.map((item) => `<li>${escapeHtml(item.topic)}</li>`).join("")}</ul>
        <form class="subtask-form" data-subtask-form="${topic}">
          <input name="subtaskTopic" maxlength="160" placeholder="Add a subtask" aria-label="New subtask" required>
          <button type="submit">Add</button>
        </form>
      </div>` : ""}
    </article>`;
  }).join("");
}

function renderCalendar() {
  const year = state.calendarMonth.getFullYear();
  const month = state.calendarMonth.getMonth();
  document.querySelector("#calendar-month").textContent = state.calendarMonth.toLocaleDateString(undefined, { month: "long", year: "numeric" });
  const firstDay = new Date(year, month, 1);
  const mondayOffset = (firstDay.getDay() + 6) % 7;
  const lastDay = new Date(year, month + 1, 0).getDate();
  const dueDates = new Set((state.dashboard.tasks || []).map((task) => {
    const value = String(task.due_date || "");
    return value.length === 8 ? `${value.slice(0, 4)}-${value.slice(4, 6)}-${value.slice(6, 8)}` : "";
  }));
  const today = new Date();
  const days = [];
  for (let i = 0; i < mondayOffset; i += 1) {
    days.push(`<span class="calendar-day empty"></span>`);
  }
  for (let day = 1; day <= lastDay; day += 1) {
    const date = `${year}-${String(month + 1).padStart(2, "0")}-${String(day).padStart(2, "0")}`;
    const isToday = today.getFullYear() === year && today.getMonth() === month && today.getDate() === day;
    const classes = ["calendar-day", isToday ? "today" : "", dueDates.has(date) ? "has-task" : "", state.calendarDate === date ? "selected" : ""].filter(Boolean).join(" ");
    days.push(`<button class="${classes}" type="button" data-calendar-date="${date}" aria-label="${date}${dueDates.has(date) ? ", tasks due" : ""}">${day}</button>`);
  }
  document.querySelector("#calendar-days").innerHTML = days.join("");
  document.querySelector("#clear-date-filter").hidden = !state.calendarDate;
}

function render() {
  if (!state.dashboard) return;
  renderFolders();
  renderTasks();
  renderCalendar();
}

document.querySelector("#folder-grid").addEventListener("click", async (event) => {
  const addCategoryButton = event.target.closest("[data-add-category]");
  const removeButton = event.target.closest("[data-remove-folder]");
  if (addCategoryButton) {
    state.folder = addCategoryButton.dataset.addCategory;
    document.querySelector("#category-name").value = "";
    document.querySelector("#category-error").textContent = "";
    categoryDialog.showModal();
    return;
  }
  if (removeButton) {
    const folderName = removeButton.dataset.removeFolder;
    const folder = state.dashboard.folders.find((item) => item.name === folderName);
    const taskCount = folderTasks(folderName).length;
    const categoryCount = (folder?.categories?.items || folder?.categories || []).length;
    const taskLabel = `${taskCount} ${taskCount === 1 ? "task" : "tasks"}`;
    const categoryLabel = `${categoryCount} ${categoryCount === 1 ? "category" : "categories"}`;
    if (window.confirm(`Delete "${folderName}" and its ${taskLabel} and ${categoryLabel}? This cannot be undone.`)) {
      try {
        state.dashboard = await api("/api/folders", {
          method: "DELETE",
          body: JSON.stringify({ name: folderName })
        });
        render();
      } catch (error) {
        showToast(error.message);
      }
    }
    return;
  }
  const folderCard = event.target.closest("[data-open-folder]");
  if (folderCard) {
    state.folder = folderCard.dataset.openFolder;
    state.category = "";
    render();
  }
});

document.querySelector("#category-list").addEventListener("click", async (event) => {
  const select = event.target.closest("[data-category]");
  const remove = event.target.closest("[data-delete-category]");
  if (select) {
    state.category = select.dataset.category;
    render();
    return;
  }
  if (remove && window.confirm(`Remove category "${remove.dataset.deleteCategory}"? Its tasks will stay in this folder.`)) {
    try {
      state.dashboard = await api("/api/categories", {
        method: "DELETE",
        body: JSON.stringify({
          folderName: state.folder,
          categoryName: remove.dataset.deleteCategory
        })
      });
      state.category = "";
      render();
    } catch (error) {
      showToast(error.message);
    }
  }
});

document.querySelector("#add-folder-button").addEventListener("click", async () => {
  const name = window.prompt("Name your new folder");
  if (!name?.trim()) return;
  try {
    state.dashboard = await api("/api/folders", {
      method: "POST",
      body: JSON.stringify({ name: name.trim() })
    });
    render();
  } catch (error) {
    showToast(error.message);
  }
});

document.querySelector("#add-category-button").addEventListener("click", () => {
  document.querySelector("#category-name").value = "";
  document.querySelector("#category-error").textContent = "";
  categoryDialog.showModal();
});

document.querySelector("#category-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const name = document.querySelector("#category-name").value.trim();
  const color = document.querySelector("#category-color").value;
  try {
    state.dashboard = await api("/api/categories", {
      method: "POST",
      body: JSON.stringify({ folderName: state.folder, categoryName: name, color })
    });
    categoryDialog.close();
    render();
  } catch (error) {
    document.querySelector("#category-error").textContent = error.message;
  }
});

function populateTaskFolderOptions() {
  const folderSelect = document.querySelector("#task-folder");
  const categorySelect = document.querySelector("#task-category");
  folderSelect.innerHTML = `<option value="">No folder</option>` +
    state.dashboard.folders.map((folder) => `<option value="${escapeHtml(folder.name)}">${escapeHtml(folder.name)}</option>`).join("");
  folderSelect.value = state.folder || "";

  const fillCategories = () => {
    const folder = state.dashboard.folders.find((item) => item.name === folderSelect.value);
    const items = folder?.categories?.items || folder?.categories || [];
    categorySelect.innerHTML = `<option value="">No category</option>` + items.map((item) => {
      const name = typeof item === "string" ? item : item.name;
      return `<option value="${escapeHtml(name)}">${escapeHtml(name)}</option>`;
    }).join("");
    categorySelect.disabled = !folder;
    if (state.category && folder?.name === state.folder) {
      categorySelect.value = state.category;
    }
  };
  folderSelect.onchange = fillCategories;
  fillCategories();
}

document.querySelector("#add-task-button").addEventListener("click", () => {
  document.querySelector("#task-error").textContent = "";
  document.querySelector("#task-form").reset();
  const today = new Date();
  document.querySelector("#task-date").value = [
    today.getFullYear(),
    String(today.getMonth() + 1).padStart(2, "0"),
    String(today.getDate()).padStart(2, "0")
  ].join("-");
  populateTaskFolderOptions();
  taskDialog.showModal();
});

document.querySelector("#task-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const dueDate = document.querySelector("#task-date").value;
  const body = {
    topic: document.querySelector("#task-topic").value.trim(),
    rank: 1,
    dueDate: dateNumber(dueDate),
    durationChoice: Number(document.querySelector("#task-duration").value),
    note: document.querySelector("#task-note").value,
    folderName: document.querySelector("#task-folder").value,
    categoryName: document.querySelector("#task-category").value
  };
  try {
    state.dashboard = await api("/api/tasks", {
      method: "POST",
      body: JSON.stringify(body)
    });
    taskDialog.close();
    render();
    showToast("Task added.");
  } catch (error) {
    document.querySelector("#task-error").textContent = error.message;
  }
});

document.querySelectorAll("[data-close-dialog]").forEach((button) => {
  button.addEventListener("click", () => button.closest("dialog").close());
});

document.querySelector("#task-list").addEventListener("click", async (event) => {
  const noteButton = event.target.closest("[data-note]");
  const subtaskButton = event.target.closest("[data-subtasks]");
  const saveNoteButton = event.target.closest("[data-save-note]");
  const deleteButton = event.target.closest("[data-delete-task]");
  if (noteButton) {
    const topic = noteButton.dataset.note;
    if (state.openNotes.has(topic)) state.openNotes.delete(topic);
    else state.openNotes.add(topic);
    renderTasks();
    return;
  }
  if (subtaskButton) {
    const topic = subtaskButton.dataset.subtasks;
    if (state.openSubtasks.has(topic)) state.openSubtasks.delete(topic);
    else state.openSubtasks.add(topic);
    renderTasks();
    return;
  }
  if (saveNoteButton) {
    const topic = saveNoteButton.dataset.saveNote;
    const note = document.querySelector(`[data-note-editor="${CSS.escape(topic)}"]`).value;
    try {
      await api("/api/tasks/note", {
        method: "POST",
        body: JSON.stringify({ topic, note })
      });
      await loadDashboard();
      state.openNotes.add(topic);
      render();
      showToast("Note saved.");
    } catch (error) {
      showToast(error.message);
    }
    return;
  }
  if (deleteButton && window.confirm(`Delete "${deleteButton.dataset.deleteTask}"?`)) {
    try {
      state.dashboard = await api("/api/tasks", {
        method: "DELETE",
        body: JSON.stringify({ topic: deleteButton.dataset.deleteTask })
      });
      render();
    } catch (error) {
      showToast(error.message);
    }
  }
});

document.querySelector("#task-list").addEventListener("submit", async (event) => {
  const form = event.target.closest("[data-subtask-form]");
  if (!form) return;
  event.preventDefault();
  const input = form.elements.subtaskTopic;
  try {
    await api("/api/tasks/subtask", {
      method: "POST",
      body: JSON.stringify({
        parentTopic: form.dataset.subtaskForm,
        subtaskTopic: input.value.trim()
      })
    });
    await loadDashboard();
    state.openSubtasks.add(form.dataset.subtaskForm);
    render();
    showToast("Subtask added.");
  } catch (error) {
    showToast(error.message);
  }
});

document.querySelector("#calendar-days").addEventListener("click", (event) => {
  const day = event.target.closest("[data-calendar-date]");
  if (!day) return;
  state.calendarDate = state.calendarDate === day.dataset.calendarDate ? "" : day.dataset.calendarDate;
  renderTasks();
  renderCalendar();
});

document.querySelector("#calendar-prev").addEventListener("click", () => {
  state.calendarMonth = new Date(state.calendarMonth.getFullYear(), state.calendarMonth.getMonth() - 1, 1);
  renderCalendar();
});

document.querySelector("#calendar-next").addEventListener("click", () => {
  state.calendarMonth = new Date(state.calendarMonth.getFullYear(), state.calendarMonth.getMonth() + 1, 1);
  renderCalendar();
});

document.querySelector("#clear-date-filter").addEventListener("click", () => {
  state.calendarDate = "";
  renderTasks();
  renderCalendar();
});

if (state.email) {
  loadDashboard().catch(() => {
    localStorage.removeItem("taskManagerEmail");
    state.email = "";
    showAuth();
  });
} else {
  setAuthMode(false);
}
