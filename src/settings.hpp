#include <nwo5.silly-api/cache/include.hpp>

using namespace nwo5::cache;

namespace settings {
    inline SettingCache<bool> freemove_lock{"freemove-axis-lock"};
    inline SettingCache<bool> esc_deselect{"esc-deselect"};
    inline SettingCache<bool> selected_objects("selected-objects");
    inline SettingCache<bool> right_click_delete{"right-click-delete"};
    inline SettingCache<bool> pause_menu_motd{"pause-menu-motd"};
}
