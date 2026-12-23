// Added by NightcapBrothers.
#ifndef NIGHTCAP_UI_TRANSLATED_GTK_H_
#define NIGHTCAP_UI_TRANSLATED_GTK_H_

// Include last. From here on, the GTK calls that show text translate it, so
// the code keeps its English and new text needs only a line in portuguese.cc.
// Each macro names the function it wraps, which C++ does not expand again.

#include <adwaita.h>

#include <string>

#include "ui/translate.h"

namespace nightcap::ui {

// Keeps the text alive until the call it is an argument of returns.
class Shown {
 public:
  explicit Shown(const char* text)
      : null_(text == nullptr), text_(null_ ? std::string() : Tr(text)) {}
  const char* get() const { return null_ ? nullptr : text_.c_str(); }

 private:
  bool null_;
  std::string text_;
};

inline void AddResponses(AdwAlertDialog*) {}
template <typename... More>
void AddResponses(AdwAlertDialog* dialog, const char* id, const char* label,
                  More... more) {
  adw_alert_dialog_add_response(dialog, id, Shown(label).get());
  if constexpr (sizeof...(more) >= 2) AddResponses(dialog, more...);
}

inline GtkStringList* NewStringList(const char* const* strings) {
  GtkStringList* list = gtk_string_list_new(nullptr);
  for (; strings != nullptr && *strings != nullptr; ++strings) {
    gtk_string_list_append(list, Shown(*strings).get());
  }
  return list;
}

}  // namespace nightcap::ui

#define NIGHTCAP_TR(text) ::nightcap::ui::Shown(text).get()

#define gtk_label_new(text) gtk_label_new(NIGHTCAP_TR(text))
#define gtk_label_set_text(label, text) \
  gtk_label_set_text(label, NIGHTCAP_TR(text))
#define gtk_button_new_with_label(text) \
  gtk_button_new_with_label(NIGHTCAP_TR(text))
#define gtk_button_set_label(button, text) \
  gtk_button_set_label(button, NIGHTCAP_TR(text))
#define gtk_widget_set_tooltip_text(widget, text) \
  gtk_widget_set_tooltip_text(widget, NIGHTCAP_TR(text))
#define gtk_tooltip_set_text(tooltip, text) \
  gtk_tooltip_set_text(tooltip, NIGHTCAP_TR(text))
#define gtk_window_set_title(window, text) \
  gtk_window_set_title(window, NIGHTCAP_TR(text))
#define gtk_entry_set_placeholder_text(entry, text) \
  gtk_entry_set_placeholder_text(entry, NIGHTCAP_TR(text))
#define gtk_search_entry_set_placeholder_text(entry, text) \
  gtk_search_entry_set_placeholder_text(entry, NIGHTCAP_TR(text))
#define gtk_file_dialog_set_title(dialog, text) \
  gtk_file_dialog_set_title(dialog, NIGHTCAP_TR(text))
#define gtk_file_filter_set_name(filter, text) \
  gtk_file_filter_set_name(filter, NIGHTCAP_TR(text))
#define gtk_color_dialog_set_title(dialog, text) \
  gtk_color_dialog_set_title(dialog, NIGHTCAP_TR(text))
#define gtk_string_list_append(list, text) \
  gtk_string_list_append(list, NIGHTCAP_TR(text))
#define gtk_string_list_new(strings) ::nightcap::ui::NewStringList(strings)
#define g_menu_append(menu, text, action) \
  g_menu_append(menu, NIGHTCAP_TR(text), action)
#define adw_preferences_row_set_title(row, text) \
  adw_preferences_row_set_title(row, NIGHTCAP_TR(text))
#define adw_action_row_set_subtitle(row, text) \
  adw_action_row_set_subtitle(row, NIGHTCAP_TR(text))
#define adw_expander_row_set_subtitle(row, text) \
  adw_expander_row_set_subtitle(row, NIGHTCAP_TR(text))
#define adw_preferences_group_set_title(group, text) \
  adw_preferences_group_set_title(group, NIGHTCAP_TR(text))
#define adw_preferences_group_set_description(group, text) \
  adw_preferences_group_set_description(group, NIGHTCAP_TR(text))
#define adw_status_page_set_title(page, text) \
  adw_status_page_set_title(page, NIGHTCAP_TR(text))
#define adw_status_page_set_description(page, text) \
  adw_status_page_set_description(page, NIGHTCAP_TR(text))
#define adw_window_title_new(title, subtitle) \
  adw_window_title_new(NIGHTCAP_TR(title), NIGHTCAP_TR(subtitle))
#define adw_window_title_set_title(widget, text) \
  adw_window_title_set_title(widget, NIGHTCAP_TR(text))
#define adw_window_title_set_subtitle(widget, text) \
  adw_window_title_set_subtitle(widget, NIGHTCAP_TR(text))
#define adw_button_content_set_label(content, text) \
  adw_button_content_set_label(content, NIGHTCAP_TR(text))
#define adw_banner_new(text) adw_banner_new(NIGHTCAP_TR(text))
#define adw_banner_set_title(banner, text) \
  adw_banner_set_title(banner, NIGHTCAP_TR(text))
#define adw_banner_set_button_label(banner, text) \
  adw_banner_set_button_label(banner, NIGHTCAP_TR(text))
#define adw_toast_new(text) adw_toast_new(NIGHTCAP_TR(text))
#define adw_dialog_set_title(dialog, text) \
  adw_dialog_set_title(dialog, NIGHTCAP_TR(text))
#define adw_navigation_page_new(child, text) \
  adw_navigation_page_new(child, NIGHTCAP_TR(text))
#define adw_navigation_page_set_title(page, text) \
  adw_navigation_page_set_title(page, NIGHTCAP_TR(text))
#define adw_alert_dialog_new(heading, body) \
  adw_alert_dialog_new(NIGHTCAP_TR(heading), NIGHTCAP_TR(body))
#define adw_alert_dialog_set_body(dialog, text) \
  adw_alert_dialog_set_body(dialog, NIGHTCAP_TR(text))
#define adw_alert_dialog_add_response(dialog, id, text) \
  adw_alert_dialog_add_response(dialog, id, NIGHTCAP_TR(text))
#define adw_alert_dialog_add_responses(...) \
  ::nightcap::ui::AddResponses(__VA_ARGS__)

#endif  // NIGHTCAP_UI_TRANSLATED_GTK_H_
