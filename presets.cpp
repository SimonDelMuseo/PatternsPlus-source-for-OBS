#include <string.h>

#include <string>
#include <unordered_map>

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QStringList>
#include <QTimer>

#include <util/bmem.h>

#include "presets.hpp"
#include "background.hpp"
#include "shapes.hpp"
#include "mixer.hpp"

#define PRESET_VERSION 1
#define PRESET_FACTORY_DIR ":/presets"
#define PRESET_SNAPSHOT_KEY "preset_snapshot"

static std::unordered_map<obs_properties_t *, std::string> g_preset_applied;

static QString presets_user_dir()
{
    char *path = obs_module_config_path("presets");
    QString dir = path ? QString::fromUtf8(path) : QString();
    if (path)
        bfree(path);
    if (!dir.isEmpty())
        QDir().mkpath(dir);
    return dir;
}

static QStringList preset_names(const QString &dir)
{
    QStringList out;
    const QStringList files =
        QDir(dir).entryList(QStringList(QStringLiteral("*.json")),
                    QDir::Files, QDir::Name);
    for (const QString &f : files)
        out << QFileInfo(f).completeBaseName();
    return out;
}

static QStringList presets_factory_names()
{
    return preset_names(QString::fromUtf8(PRESET_FACTORY_DIR));
}

static QStringList presets_user_names()
{
    const QStringList factory = presets_factory_names();
    QStringList out;
    for (const QString &n : preset_names(presets_user_dir())) {
        if (!factory.contains(n, Qt::CaseInsensitive))
            out << n;
    }
    return out;
}

static bool preset_is_factory(const QString &name)
{
    return presets_factory_names().contains(name, Qt::CaseInsensitive);
}

static bool preset_valid_name(const char *name)
{
    if (!name || !*name)
        return false;
    if (strchr(name, '/') || strchr(name, '\\') || strstr(name, ".."))
        return false;
    return true;
}

static obs_data_t *preset_materialize(obs_data_t *overlay)
{
    obs_data_t *tmp = obs_data_create();
    background_defaults(tmp);
    shapes_defaults(tmp);
    mixer_defaults(tmp);
    if (overlay)
        obs_data_apply(tmp, overlay);

    obs_data_t *mat = nullptr;
    const char *json = obs_data_get_json_with_defaults(tmp);
    if (json)
        mat = obs_data_create_from_json(json);
    if (mat) {
        obs_data_release(tmp);
    } else {
        mat = tmp;
    }

    obs_data_unset_user_value(mat, PRESET_KEY);
    obs_data_unset_user_value(mat, PRESET_SNAPSHOT_KEY);
    return mat;
}

static void preset_snapshot_store(obs_source_t *source)
{
    obs_data_t *cur = obs_source_get_settings(source);
    if (!cur)
        return;
    obs_data_t *snap = obs_data_create();
    obs_data_apply(snap, cur);
    obs_data_unset_user_value(snap, PRESET_KEY);
    obs_data_unset_user_value(snap, PRESET_SNAPSHOT_KEY);
    obs_data_set_obj(cur, PRESET_SNAPSHOT_KEY, snap);
    obs_data_release(snap);
    obs_data_release(cur);
}

static void preset_restore(obs_data_t *settings)
{
    obs_data_t *def = preset_materialize(nullptr);
    obs_data_apply(settings, def);
    obs_data_release(def);

    obs_data_t *snap =
        obs_data_get_obj(settings, PRESET_SNAPSHOT_KEY);
    if (snap) {
        obs_data_apply(settings, snap);
        obs_data_release(snap);
    }
}

static obs_data_t *preset_load(const QString &name, bool factory)
{
    if (!preset_valid_name(name.toUtf8().constData()))
        return nullptr;

    const QString path = factory
        ? QString::fromUtf8(PRESET_FACTORY_DIR) +
              QLatin1Char('/') + name + QLatin1String(".json")
        : presets_user_dir() + QLatin1Char('/') + name +
              QLatin1String(".json");

    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return nullptr;
    const QByteArray raw = f.readAll();
    f.close();
    obs_data_t *root = obs_data_create_from_json(raw.constData());
    if (!root)
        return nullptr;

    obs_data_t *inner = nullptr;
    if (obs_data_get_int(root, "preset_version") >= 1)
        inner = obs_data_get_obj(root, "settings");
    obs_data_release(root);
    return inner;
}

static QString preset_unique_base(const QString &base)
{
    const QString dir = presets_user_dir();
    const QStringList factory = presets_factory_names();
    auto taken = [&](const QString &b) {
        return factory.contains(b, Qt::CaseInsensitive) ||
               QFileInfo::exists(dir + QLatin1Char('/') + b +
                         QLatin1String(".json"));
    };
    if (!taken(base))
        return base;
    for (int i = 1; i <= 999; i++) {
        const QString cand =
            base + QLatin1Char('-') + QString::number(i);
        if (!taken(cand))
            return cand;
    }
    return base;
}

static bool preset_apply(obs_source_t *source, const QString &name,
                 bool factory, obs_data_t *view_settings)
{
    obs_data_t *inner = preset_load(name, factory);
    if (!inner)
        return false;
    obs_data_t *mat = preset_materialize(inner);
    const QByteArray nameUtf8 = name.toUtf8();
    obs_data_set_string(mat, PRESET_KEY, nameUtf8.constData());

    obs_data_t *src_settings = obs_source_get_settings(source);
    obs_data_apply(src_settings, mat);
    if (view_settings && view_settings != src_settings)
        obs_data_apply(view_settings, mat);
    obs_source_update(source, src_settings);

    obs_data_release(src_settings);
    obs_data_release(mat);
    obs_data_release(inner);
    return true;
}

static void preset_refresh_source(obs_source_t *source)
{
    obs_source_t *ref = obs_source_get_ref(source);
    if (!ref)
        return;
    if (!qApp) {
        obs_source_update_properties(ref);
        obs_source_release(ref);
        return;
    }
    QTimer::singleShot(0, qApp, [ref]() {
        obs_source_update_properties(ref);
        obs_source_release(ref);
    });
}

static bool preset_changed(obs_properties_t *props, obs_property_t *,
                   obs_data_t *settings)
{
    const char *raw = obs_data_get_string(settings, PRESET_KEY);
    const std::string name = raw ? raw : "";
    std::string &last = g_preset_applied[props];

    if (last == name)
        return false;
    last = name;
    obs_source_t *source = props_source(props);
    if (!source)
        return false;

    if (name.empty()) {
        preset_restore(settings);
        obs_data_set_string(settings, PRESET_KEY, "");
        obs_source_update(source, settings);
        preset_refresh_source(source);
        return false;
    }

    const QString qname = QString::fromUtf8(name.c_str());
    preset_snapshot_store(source);
    if (!preset_apply(source, qname,
                  preset_is_factory(qname), settings)) {
        QMessageBox::warning(
            QApplication::activeWindow(),
            QString::fromUtf8(obs_module_text("PresetLabel")),
            QString::fromUtf8(obs_module_text("PresetLoadError"))
                .arg(qname));
        obs_data_set_string(settings, PRESET_KEY, "");
        last.clear();
        obs_source_update(source, settings);
    }
    preset_refresh_source(source);
    return false;
}

static bool preset_export_cb(obs_properties_t *props, obs_property_t *,
                 void *)
{
    obs_source_t *source = props_source(props);
    if (!source)
        return false;

    QString suggested = QStringLiteral("Preset.json");
    obs_data_t *st = obs_source_get_settings(source);
    const char *sel = obs_data_get_string(st, PRESET_KEY);
    if (preset_valid_name(sel) &&
        !preset_is_factory(QString::fromUtf8(sel))) {
        suggested = QString::fromUtf8(sel) + QLatin1String(".json");
    }
    obs_data_release(st);

    QString path = QFileDialog::getSaveFileName(
        QApplication::activeWindow(),
        QString::fromUtf8(obs_module_text("PresetExportTitle")),
        presets_user_dir() + QLatin1Char('/') + suggested,
        QString::fromUtf8(obs_module_text("PresetFileFilter")));
    if (path.isEmpty())
        return false;
    if (!path.endsWith(QLatin1String(".json"), Qt::CaseInsensitive))
        path += QLatin1String(".json");

    QFileInfo fi(path);
    QString base = fi.completeBaseName();
    const bool in_user_dir =
        QString::compare(QDir::cleanPath(fi.absolutePath()),
                 QDir::cleanPath(presets_user_dir()),
                 Qt::CaseInsensitive) == 0;
    if (in_user_dir && preset_is_factory(base)) {
        base = preset_unique_base(base);
        path = presets_user_dir() + QLatin1Char('/') + base +
               QLatin1String(".json");
    }

    obs_data_t *cur = obs_source_get_settings(source);
    obs_data_t *mat = preset_materialize(cur);
    obs_data_t *root = obs_data_create();
    obs_data_set_int(root, "preset_version", PRESET_VERSION);
    obs_data_set_obj(root, "settings", mat);
    const bool ok = obs_data_save_json_pretty_safe(
        root, path.toUtf8().constData(), "tmp", "bak");
    obs_data_release(root);
    obs_data_release(mat);
    obs_data_release(cur);

    if (!ok) {
        QMessageBox::warning(QApplication::activeWindow(),
                     QString::fromUtf8(obs_module_text("PresetLabel")),
                     QString::fromUtf8(
                         obs_module_text("PresetSaveError")));
        return false;
    }

    if (in_user_dir) {
        const QByteArray baseUtf8 = base.toUtf8();
        obs_data_t *s2 = obs_source_get_settings(source);
        obs_data_set_string(s2, PRESET_KEY, baseUtf8.constData());
        obs_source_update(source, s2);
        obs_data_release(s2);
        g_preset_applied[props] = base.toStdString();
        obs_source_update_properties(source);
    }
    return false;
}

static bool preset_import_cb(obs_properties_t *props, obs_property_t *,
                 void *)
{
    obs_source_t *source = props_source(props);
    if (!source)
        return false;

    const QString path = QFileDialog::getOpenFileName(
        QApplication::activeWindow(),
        QString::fromUtf8(obs_module_text("PresetImportTitle")),
        presets_user_dir(),
        QString::fromUtf8(obs_module_text("PresetFileFilter")));
    if (path.isEmpty())
        return false;

    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        f.close();
    } else {
        const QByteArray raw = f.readAll();
        f.close();
        obs_data_t *root = obs_data_create_from_json(raw.constData());
        obs_data_t *inner = nullptr;
        if (root) {
            if (obs_data_get_int(root, "preset_version") >= 1)
                inner = obs_data_get_obj(root, "settings");
            obs_data_release(root);
        }
        if (inner) {
            obs_data_release(inner);

            QFileInfo fi(path);
            const QString userDir = presets_user_dir();
            const bool same_dir =
                QString::compare(QDir::cleanPath(fi.absolutePath()),
                         QDir::cleanPath(userDir),
                         Qt::CaseInsensitive) == 0;
            QString base = fi.completeBaseName();

            if (same_dir) {
                if (preset_is_factory(base)) {
                    const QString nb =
                        preset_unique_base(base);
                    if (!QFile::rename(
                                path,
                                userDir + QLatin1Char('/') + nb +
                                    QLatin1String(".json"))) {
                        QMessageBox::warning(
                            QApplication::activeWindow(),
                            QString::fromUtf8(obs_module_text(
                                "PresetLabel")),
                            QString::fromUtf8(obs_module_text(
                                "PresetSaveError")));
                        return false;
                    }
                    base = nb;
                }
            } else {
                base = preset_unique_base(base);
                if (!QFile::copy(path,
                             userDir + QLatin1Char('/') + base +
                                 QLatin1String(".json"))) {
                    QMessageBox::warning(
                        QApplication::activeWindow(),
                        QString::fromUtf8(
                            obs_module_text("PresetLabel")),
                        QString::fromUtf8(
                            obs_module_text("PresetSaveError")));
                    return false;
                }
            }

            preset_snapshot_store(source);
            if (!preset_apply(source, base, false, nullptr)) {
                QMessageBox::warning(
                    QApplication::activeWindow(),
                    QString::fromUtf8(
                        obs_module_text("PresetLabel")),
                    QString::fromUtf8(
                        obs_module_text("PresetLoadError"))
                        .arg(base));
                return false;
            }
            g_preset_applied[props] = base.toStdString();
            obs_source_update_properties(source);
            return false;
        }
    }

    QMessageBox::warning(
        QApplication::activeWindow(),
        QString::fromUtf8(obs_module_text("PresetLabel")),
        QString::fromUtf8(obs_module_text("PresetImportError"))
            .arg(QFileInfo(path).fileName()));
    return false;
}

static bool preset_delete_cb(obs_properties_t *props, obs_property_t *,
                 void *)
{
    obs_source_t *source = props_source(props);
    if (!source)
        return false;

    obs_data_t *st = obs_source_get_settings(source);
    const char *sel = obs_data_get_string(st, PRESET_KEY);
    const QString name =
        sel ? QString::fromUtf8(sel) : QString();
    if (!preset_valid_name(sel) || preset_is_factory(name)) {
        obs_data_release(st);
        return false;
    }

    const auto answer = QMessageBox::question(
        QApplication::activeWindow(),
        QString::fromUtf8(obs_module_text("PresetDeleteTitle")),
        QString::fromUtf8(obs_module_text("PresetDeleteConfirm"))
            .arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) {
        obs_data_release(st);
        return false;
    }

    if (!QFile::remove(presets_user_dir() + QLatin1Char('/') +
               name + QLatin1String(".json"))) {
        obs_data_release(st);
        QMessageBox::warning(
            QApplication::activeWindow(),
            QString::fromUtf8(obs_module_text("PresetLabel")),
            QString::fromUtf8(
                obs_module_text("PresetDeleteError")));
        return false;
    }

    preset_restore(st);
    obs_data_set_string(st, PRESET_KEY, "");
    obs_source_update(source, st);
    obs_data_release(st);
    g_preset_applied[props].clear();
    obs_source_update_properties(source);
    return false;
}

void presets_defaults(obs_data_t *data)
{
    obs_data_set_default_string(data, PRESET_KEY, "");
}

void presets_properties(obs_properties_t *props, obs_source_t *source)
{
    std::string sel;
    if (source) {
        obs_data_t *st = obs_source_get_settings(source);
        const char *v = obs_data_get_string(st, PRESET_KEY);
        if (v)
            sel = v;
        obs_data_release(st);
    }
    g_preset_applied[props] = sel;
    const QStringList factory = presets_factory_names();
    const QStringList users = presets_user_names();

    obs_property_t *list = obs_properties_add_list(
        props, PRESET_KEY, obs_module_text("PresetLabel"),
        OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
    obs_property_list_add_string(list, obs_module_text("PresetNone"),
                     "");
    for (const QString &n : factory) {
        const QByteArray u = n.toUtf8();
        QString visible = n;
        visible.remove(QLatin1Char(' '));
        const QByteArray key =
            QByteArrayLiteral("PresetName.") + visible.toUtf8();
        const char *disp = obs_module_text(key.constData());
        const bool translated =
            disp && strcmp(disp, key.constData()) != 0;
        obs_property_list_add_string(
            list, translated ? disp : u.constData(), u.constData());
    }
    for (const QString &n : users) {
        const QByteArray u = n.toUtf8();
        obs_property_list_add_string(list, u.constData(), u.constData());
    }
    obs_property_set_modified_callback(list, preset_changed);

    obs_property_t *pexp = obs_properties_add_button(
        props, "preset_export", obs_module_text("PresetExport"),
        preset_export_cb);
    obs_property_t *pimp = obs_properties_add_button(
        props, "preset_import", obs_module_text("PresetImport"),
        preset_import_cb);
    obs_property_t *pdel = obs_properties_add_button(
        props, "preset_delete", obs_module_text("PresetDelete"),
        preset_delete_cb);

    const QString qsel = QString::fromUtf8(sel.c_str());
    const bool user_sel =
        !sel.empty() && !preset_is_factory(qsel) &&
        QFileInfo::exists(presets_user_dir() + QLatin1Char('/') +
                  qsel + QLatin1String(".json"));
    obs_property_set_visible(pexp, true);
    obs_property_set_visible(pimp, true);
    obs_property_set_visible(pdel, user_sel);
}
