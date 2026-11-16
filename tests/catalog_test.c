#define main software_center_application_main
#include "../src/GnuChanSoftwareCenter.c"
#undef main

#include <assert.h>

static void test_catalog_metadata(void) {
    static const char catalog[] =
        "Package: sample-browser\n"
        "Version: 1.0\n"
        "Section: web\n"
        "Description-en: A web browser\n"
        " that follows Debian package metadata.\n"
        "Description-md5: 1234567890abcdef\n"
        "Maintainer: Example Maintainer <maintainer@example.invalid>\n"
        "Homepage: https://example.invalid/browser\n"
        "Installed-Size: 2048\n"
        "Size: 409600\n"
        "Tag: role::program, interface::graphical,\n"
        " web::browser, use::browsing\n"
        "\n"
        "Package: web-library\n"
        "Version: 1.0\n"
        "Section: web\n"
        "Description-en: Shared support library for web applications.\n"
        "Tag: role::shared-lib\n"
        "\n"
        "Package: learning-tool\n"
        "Version: 1.0\n"
        "Section: education\n"
        "Description: Learning tools\n"
        "\n"
        "Package: science-tool\n"
        "Version: 1.0\n"
        "Section: science\n"
        "Description: Scientific tools\n"
        "\n"
        "Package: sample-fonts\n"
        "Version: 2.0\n"
        "Section: fonts\n"
        "Description: A sample font family\n"
        "\n"
        "Package: font-tool\n"
        "Version: 1.0\n"
        "Section: misc\n"
        "Description: Font support tool\n"
        "Tag: role::font\n"
        "\n"
        "Package: sample-terminal\n"
        "Version: 1.0\n"
        "Section: admin\n"
        "Description: A terminal utility\n"
        "Tag: interface::commandline\n"
        "\n"
        "Package: sample-graphics\n"
        "Version: 1.0\n"
        "Section: graphics\n"
        "Description: A graphical editor\n"
        "Tag: interface::x11\n"
        "\n"
        "Package: sample-game\n"
        "Version: 1.0\n"
        "Section: games\n"
        "Description: A game that needs separate content\n"
        "Depends: sample-game-data\n"
        "\n"
        "Package: sample-game-data\n"
        "Version: 1.0\n"
        "Section: games\n"
        "Description: Game data files for the sample game\n"
        "\n"
        "Package: gimp\n"
        "Version: 3.0\n"
        "Section: graphics\n"
        "Description: GNU Image Manipulation Program\n"
        "Tag: field::arts, interface::graphical\n"
        "\n"
        "Package: blender\n"
        "Version: 4.3\n"
        "Section: graphics\n"
        "Description: 3D creation suite\n"
        "Tag: field::arts, interface::3d, interface::graphical\n"
        "\n"
        "Package: lutris\n"
        "Version: 0.5\n"
        "Section: contrib/games\n"
        "Description: Open gaming platform and game launcher\n"
        "Tag: interface::commandline\n"
        "\n"
        "Package: supertuxkart\n"
        "Version: 1.5\n"
        "Section: games\n"
        "Description: A kart racing game\n"
        "Depends: supertuxkart-data, libc6\n"
        "\n"
        "Package: hunspell-tr\n"
        "Version: 1.0\n"
        "Section: localization\n"
        "Description: Turkish dictionary for the Hunspell spell checker\n"
        "\n";
    FILE *fp = fmemopen((void *)catalog, sizeof(catalog) - 1, "r");
    assert(fp != NULL);
    parse_available_catalog(fp);
    fclose(fp);

    Package *browser = pkg_find("sample-browser");
    assert(browser != NULL);
    assert(browser->category == CATEGORY_BROWSER);
    assert(strstr(browser->desc, "Debian package metadata") != NULL);
    assert(view_matches(VIEW_BROWSER, browser));
    assert(strcmp(browser->maintainer,
                   "Example Maintainer <maintainer@example.invalid>") == 0);
    assert(strcmp(browser->homepage,
                   "https://example.invalid/browser") == 0);
    assert(browser->installed_size_kb == 2048);
    assert(browser->download_size_bytes == 409600);
    assert(pkg_matches_search(browser, "Example Maintainer"));
    assert(pkg_matches_search(browser, "1.0"));

    Package *library = pkg_find("web-library");
    assert(library != NULL);
    assert(library->category == CATEGORY_INTERNET);
    assert(!view_matches(VIEW_BROWSER, library));

    Package *education = pkg_find("learning-tool");
    Package *science = pkg_find("science-tool");
    assert(education && education->category == CATEGORY_EDUCATION);
    assert(science && science->category == CATEGORY_SCIENCE);

    Package *fonts = pkg_find("sample-fonts");
    Package *font_tool = pkg_find("font-tool");
    assert(fonts && fonts->category == CATEGORY_FONTS);
    assert(view_matches(VIEW_FONTS, fonts));
    assert(pkg_matches_search(fonts, "sample font"));
    assert(font_tool && font_tool->category == CATEGORY_FONTS);
    assert(view_matches(VIEW_FONTS, font_tool));
    Package *terminal = pkg_find("sample-terminal");
    Package *graphics = pkg_find("sample-graphics");
    Package *game = pkg_find("sample-game");
    Package *game_data = pkg_find("sample-game-data");
    Package *gimp = pkg_find("gimp");
    Package *blender = pkg_find("blender");
    Package *lutris = pkg_find("lutris");
    Package *kart = pkg_find("supertuxkart");
    Package *language = pkg_find("hunspell-tr");
    assert(terminal && terminal->kind == PACKAGE_KIND_TERMINAL);
    assert(view_matches(VIEW_SYSTEM_TERMINAL, terminal));
    assert(graphics && graphics->kind == PACKAGE_KIND_GRAPHICAL);
    assert(view_matches(VIEW_GRAPHICS_OTHER, graphics));
    assert(game && game->game_kind == GAME_PACKAGE_NEEDS_DATA);
    assert(view_matches(VIEW_GAMES_DATA, game));
    assert(game_data && game_data->game_kind == GAME_PACKAGE_DATA);
    assert(view_matches(VIEW_GAMES_DATA, game_data));
    assert(!view_matches(VIEW_GAMES_FULL, game_data));
    assert(gimp && gimp->category == CATEGORY_GRAPHICS);
    assert(view_matches(VIEW_GRAPHICS_PHOTO, gimp));
    assert(blender && blender->kind == PACKAGE_KIND_GRAPHICAL);
    assert(view_matches(VIEW_GRAPHICS_3D, blender));
    assert(lutris && lutris->game_kind == GAME_PACKAGE_LAUNCHER);
    assert(view_matches(VIEW_GAMES_LAUNCHERS, lutris));
    assert(!view_matches(VIEW_GAMES_FULL, lutris));
    assert(kart && kart->game_kind == GAME_PACKAGE_NEEDS_DATA);
    assert(view_matches(VIEW_GAMES_DATA, kart));
    assert(!view_matches(VIEW_GAMES_LAUNCHERS, kart));
    assert(language && language->category == CATEGORY_EDUCATION);
    assert(view_matches(VIEW_EDUCATION_LANGUAGE, language));
    assert(compare_visible_entries(
               &(VisibleEntry){.pkg = gimp},
               &(VisibleEntry){.pkg = library}) < 0);
    assert(list_visible_rows() > 0);
    assert(LIST_TOP + list_visible_rows() * ITEM_H <= LIST_BOTTOM);
    assert(pkg_matches_search(terminal, "terminal"));
    assert(pkg_matches_search(game_data, "game data"));
    assert(version_valid("0.31"));
    assert(version_valid("1.2.3"));
    assert(!version_valid("1.2.3.4"));
    assert(version_newer("0.31", "0.3.2"));
    assert(!version_newer("0.3.1", "0.3.2"));
    assert(valid_package_name("libc6:amd64"));
    assert(!valid_package_name("libc6:amd64:invalid"));
    assert(!valid_package_name("libc6:"));
}

static void test_installed_gnuchan_version_precedence(void) {
    char root_template[] = "/tmp/gnuchan-software-center-test.XXXXXX";
    char *root = mkdtemp(root_template);
    assert(root != NULL);

    char config_dir[512], config_path[1024], versions_dir[512];
    char version_path[1024], local_bin[512], gcl_path[1024];
    snprintf(config_dir, sizeof(config_dir), "%s/.config/GnuChanSoftwareCenter",
             root);
    snprintf(config_path, sizeof(config_path), "%s/GnuChanSoftwareCenter.conf",
             config_dir);
    snprintf(versions_dir, sizeof(versions_dir), "%s/versions", root);
    snprintf(version_path, sizeof(version_path),
             "%s/GnuChanSoftwareCenter.txt", versions_dir);
    snprintf(local_bin, sizeof(local_bin), "%s/.local/bin", root);
    snprintf(gcl_path, sizeof(gcl_path), "%s/gcl", local_bin);
    assert(access(root, F_OK) == 0);
    char config_root[512];
    snprintf(config_root, sizeof(config_root), "%s/.config", root);
    char local_root[512];
    snprintf(local_root, sizeof(local_root), "%s/.local", root);
    assert(mkdir(config_root, 0700) == 0);
    assert(mkdir(config_dir, 0700) == 0);
    assert(mkdir(versions_dir, 0700) == 0);
    assert(mkdir(local_root, 0700) == 0);
    assert(mkdir(local_bin, 0700) == 0);
    FILE *gcl = fopen(gcl_path, "w");
    assert(gcl != NULL);
    fputs("#!/bin/sh\n", gcl);
    fclose(gcl);
    assert(chmod(gcl_path, 0700) == 0);

    FILE *config = fopen(config_path, "w");
    assert(config != NULL);
    fputs("Version = \"0.3.0\"\n", config);
    fclose(config);
    FILE *installed = fopen(version_path, "w");
    assert(installed != NULL);
    fputs("0.4.0\n", installed);
    fclose(installed);

    const char *xdg = getenv("XDG_CONFIG_HOME");
    char *saved_xdg = xdg ? strdup(xdg) : NULL;
    unsetenv("XDG_CONFIG_HOME");
    GnuchanRepo repo = {
        .repo = "GnuChanSoftwareCenter",
        .program = "GnuChanSoftwareCenter",
        .config_dir = "GnuChanSoftwareCenter",
        .config_file = "GnuChanSoftwareCenter.conf",
    };
    GnuchanRepo gcl_repo = {.repo = "GCL", .program = "GCL"};
    assert(repo_config_exists(root, &gcl_repo));
    char version[MAX_VERSION_LEN];
    read_gnuchan_version_from(root, &repo, versions_dir, version,
                              sizeof(version));
    assert(strcmp(version, "0.4.0") == 0);

    assert(unlink(version_path) == 0);
    read_gnuchan_version_from(root, &repo, versions_dir, version,
                              sizeof(version));
    assert(strcmp(version, "0.3.0") == 0);

    if (saved_xdg) {
        assert(setenv("XDG_CONFIG_HOME", saved_xdg, 1) == 0);
        free(saved_xdg);
    } else {
        unsetenv("XDG_CONFIG_HOME");
    }
    assert(unlink(config_path) == 0);
    assert(unlink(gcl_path) == 0);
    assert(rmdir(config_dir) == 0);
    assert(rmdir(config_root) == 0);
    assert(rmdir(versions_dir) == 0);
    assert(rmdir(local_bin) == 0);
    assert(rmdir(local_root) == 0);
    assert(rmdir(root) == 0);
}

static void test_apt_updates(void) {
    pkg_add("libc6", "1.0", "", PKG_STATE_INSTALLED, CATEGORY_SYSTEM,
            0, 0, 0);
    pkg_add("sample-browser", "1.0", "", PKG_STATE_INSTALLED,
            CATEGORY_BROWSER, 0, 0, 0);

    static const char simulation[] =
        "Inst libc6:amd64 [1.0] (2.0 Debian:stable)\n"
        "Inst sample-browser [1.0] (2.0 Debian:stable)\n"
        "Inst libc6:amd64 [1.0] (2.0 Debian:stable)\n";
    FILE *fp = fmemopen((void *)simulation, sizeof(simulation) - 1, "r");
    assert(fp != NULL);
    mark_apt_updates(fp);
    fclose(fp);

    assert(update_available == 2);
    assert(pkg_find("libc6")->has_update);
    assert(pkg_find("sample-browser")->has_update);
}

static void test_sidebar_and_repo_configs(void) {
    assert(run_queue_button_x(0) == LIST_LEFT);
    assert(run_queue_button_x(1) == LIST_LEFT + 108);
    assert(bulk_update_button_x(0) == LIST_LEFT + 108);
    assert(bulk_update_button_x(1) == LIST_LEFT + 216);
    assert(gnuchan_update_button_x(0) == LIST_LEFT + 256);
    assert(gnuchan_update_button_x(1) == LIST_LEFT + 364);

    int browser_visible = 0;
    int education_visible = 0;
    int science_visible = 0;
    int fonts_visible = 0;
    for (int i = 0; i < sidebar_count; i++) {
        assert(strcmp(sidebar_items[i].label_en, "Other") != 0);
        browser_visible |= sidebar_items[i].view == VIEW_BROWSER;
        education_visible |= sidebar_items[i].view == VIEW_EDUCATION;
        science_visible |= sidebar_items[i].view == VIEW_SCIENCE;
        fonts_visible |= sidebar_items[i].view == VIEW_FONTS;
    }
    assert(browser_visible && education_visible && science_visible &&
           fonts_visible);
    assert(strcmp(GNUCHANSOFTWARECENTER_VERSION, "0.5.0") == 0);
    assert(expanded_category == VIEW_ALL);
    expanded_category = VIEW_SYSTEM;
    assert(sidebar_item_visible(&sidebar_items[5]));
    assert(!sidebar_item_visible(&sidebar_items[11]));
    int saved_height = window_height;
    ViewId saved_view = current_view;
    window_height = 480;
    expanded_category = VIEW_GAMES;
    current_view = VIEW_GAMES_LAUNCHERS;
    sidebar_scroll_offset = 0;
    ensure_sidebar_selection_visible();
    assert(sidebar_scroll_offset > 0);
    assert(sidebar_visible_rows() <=
           sidebar_item_count() - sidebar_scroll_offset);
    window_height = saved_height;
    current_view = saved_view;
    sidebar_scroll_offset = 0;
    expanded_category = VIEW_ALL;

    int wm_config_fixed = 0;
    int browser_config_fixed = 0;
    int runner_config_fixed = 0;
    int center_update_supported = 0;
    int file_manager_update_supported = 0;
    int sound_record_update_supported = 0;
    static const char *canonical_repos[] = {
        "GnuChanWM", "GnuChanSS", "GnuChanSettings", "GnuChanDock",
        "GnuChanFetch", "GnuChanTerm", "GnuChanTop", "GnuChanWifi",
        "GnuChanLockScreen", "GnuChanNetworkManager",
        "GnuChanNotification", "GnuChanRunner", "GnuChanScreenShoot",
        "GnuChanSoftwareCenter", "GnuChanBrowser", "GnuChanDM",
        "GnuChanGUI", "GnuChanSound", "GnuChanSoundRecord",
        "GnuChanFileManager", "GCL",
    };
    assert(GNUCHAN_REPO_COUNT ==
           sizeof(canonical_repos) / sizeof(canonical_repos[0]));
    for (size_t expected = 0;
         expected < sizeof(canonical_repos) / sizeof(canonical_repos[0]);
         expected++) {
        int found = 0;
        for (size_t i = 0; i < GNUCHAN_REPO_COUNT; i++) {
            found |= strcmp(gnuchan_repos[i].repo,
                            canonical_repos[expected]) == 0;
        }
        assert(found);
    }
    for (size_t i = 0; i < GNUCHAN_REPO_COUNT; i++) {
        center_update_supported |=
            strcmp(gnuchan_repos[i].repo, "GnuChanSoftwareCenter") == 0;
        file_manager_update_supported |=
            strcmp(gnuchan_repos[i].repo, "GnuChanFileManager") == 0;
        sound_record_update_supported |=
            strcmp(gnuchan_repos[i].repo, "GnuChanSoundRecord") == 0;
        if (strcmp(gnuchan_repos[i].program, "GnuChanWM") == 0) {
            wm_config_fixed =
                strcmp(gnuchan_repos[i].config_file, "GnuChanWM.conf") == 0;
        } else if (strcmp(gnuchan_repos[i].program, "GnuChanBrowser") == 0) {
            browser_config_fixed =
                strcmp(gnuchan_repos[i].config_file,
                       "GnuChanBrowser.conf") == 0;
        } else if (strcmp(gnuchan_repos[i].program, "GnuChanRunner") == 0) {
            runner_config_fixed =
                strcmp(gnuchan_repos[i].config_file, "config.conf") == 0;
        }
    }
    assert(wm_config_fixed && browser_config_fixed && runner_config_fixed);
    assert(center_update_supported && file_manager_update_supported &&
           sound_record_update_supported);
}

static void test_system_catalog(void) {
    parse_available_catalog(stdin);
    assert(pkg_count > 1000);

    int browser_count = 0;
    int font_count = 0;
    int language_count = 0;
    for (Package *p = pkg_head; p; p = p->next) {
        browser_count += p->category == CATEGORY_BROWSER;
        font_count += p->category == CATEGORY_FONTS;
        language_count += p->subcategory == SUBCATEGORY_EDUCATION_LANGUAGE;
    }
    assert(browser_count > 0 && font_count > 0);
    Package *gimp = pkg_find("gimp");
    Package *blender = pkg_find("blender");
    Package *lutris = pkg_find("lutris");
    Package *kart = pkg_find("supertuxkart");
    if (gimp) assert(view_matches(VIEW_GRAPHICS_PHOTO, gimp));
    if (blender) assert(view_matches(VIEW_GRAPHICS_3D, blender));
    if (lutris) assert(view_matches(VIEW_GAMES_LAUNCHERS, lutris));
    if (kart) assert(!view_matches(VIEW_GAMES_LAUNCHERS, kart));
    printf("APT catalog parsed: %d packages, %d browser(s), %d font package(s), "
           "%d language resource(s); GIMP %s, Blender %s, Lutris %s, "
           "SuperTuxKart %s\n",
           pkg_count, browser_count, font_count, language_count,
           gimp ? "categorized" : "not in catalog",
           blender ? "categorized" : "not in catalog",
           lutris ? "launcher" : "not in catalog",
           kart ? "game" : "not in catalog");
}

int main(int argc, char **argv) {
    assert(pthread_mutex_init(&state_mutex, NULL) == 0);
    if (argc == 2 && strcmp(argv[1], "--system-catalog") == 0) {
        test_system_catalog();
    } else {
        test_catalog_metadata();
        test_installed_gnuchan_version_precedence();
        test_apt_updates();
        test_sidebar_and_repo_configs();
        puts("Software Center catalog tests passed");
    }
    pkg_free_all();
    pthread_mutex_destroy(&state_mutex);
    return 0;
}
