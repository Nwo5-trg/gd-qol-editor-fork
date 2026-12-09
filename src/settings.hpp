#include <nwo5.silly-api/cache/include.hpp>

using namespace nwo5::cache;

namespace settings {
    inline SettingCache<bool> freemove_lock{"freemove-axis-lock-enabled"};
    inline SettingCache<bool> esc_deselect{"esc-deselect-enabled"};
    inline SettingCache<bool> selected_objects("selected-objects-enabled");
    inline SettingCache<bool> right_click_delete{"right-click-delete-enabled"};
    inline SettingCache<bool> pause_menu_motd{"pause-menu-motd-enabled"};
}
