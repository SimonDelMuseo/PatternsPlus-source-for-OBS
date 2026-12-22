#include <obs-frontend-api.h>

#include <QApplication>
#include <QDoubleSpinBox>
#include <QEvent>
#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>
#include <QWidget>

#include <string>
#include <vector>

#include "slider-reset.hpp"
#include "background.hpp"
#include "mixer.hpp"
#include "shapes.hpp"

struct ResetSlider {
    std::string name;
    std::string desc;
    double min = 0.0;
    double max = 0.0;
    bool is_float = false;
    double def = 0.0;
    std::string suffix;
    double step = 1.0;
};

static std::vector<ResetSlider> g_sliders;

static void reset_walk(obs_properties_t *props, obs_data_t *def)
{
    obs_property_t *p = obs_properties_first(props);
    while (p) {
        obs_property_type type = obs_property_get_type(p);

        if (type == OBS_PROPERTY_GROUP) {
            reset_walk(obs_property_group_content(p), def);
        } else if (type == OBS_PROPERTY_INT &&
               obs_property_int_type(p) == OBS_NUMBER_SLIDER) {
            ResetSlider s;
            const char *suf = obs_property_int_suffix(p);
            s.name = obs_property_name(p);
            s.desc = obs_property_description(p);
            s.min = (double)obs_property_int_min(p);
            s.max = (double)obs_property_int_max(p);
            s.is_float = false;
            s.def = (double)obs_data_get_default_int(def, s.name.c_str());
            s.suffix = suf ? suf : "";
            s.step = (double)obs_property_int_step(p);
            g_sliders.push_back(s);
        } else if (type == OBS_PROPERTY_FLOAT &&
               obs_property_float_type(p) == OBS_NUMBER_SLIDER) {
            ResetSlider s;
            const char *suf = obs_property_float_suffix(p);
            s.name = obs_property_name(p);
            s.desc = obs_property_description(p);
            s.min = obs_property_float_min(p);
            s.max = obs_property_float_max(p);
            s.is_float = true;
            s.def = obs_data_get_default_double(def, s.name.c_str());
            s.suffix = suf ? suf : "";
            s.step = obs_property_float_step(p);
            g_sliders.push_back(s);
        }
        obs_property_next(&p);
    }
}

static void reset_build_table(void)
{
    obs_properties_t *props = obs_properties_create();
    obs_data_t *def = obs_data_create();

    background_properties(props);
    shapes_properties(props, nullptr);
    mixer_properties(props);
    background_defaults(def);
    shapes_defaults(def);
    mixer_defaults(def);

    g_sliders.clear();
    reset_walk(props, def);
    obs_properties_destroy(props);
    obs_data_release(def);
}

class SliderResetFilter : public QObject {
public:
    explicit SliderResetFilter(QObject *parent = nullptr)
        : QObject(parent)
    {
    }

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() != QEvent::MouseButtonDblClick)
            return false;
        if (!watched || !watched->inherits("QSlider"))
            return false;
        auto *slider = static_cast<QWidget *>(watched);

        bool in_view = false;
        for (QWidget *p = slider->parentWidget(); p;
             p = p->parentWidget()) {
            if (p->inherits("OBSPropertiesView")) {
                in_view = true;
                break;
            }
        }
        if (!in_view)
            return false;

        QFormLayout *form = nullptr;
        for (QWidget *p = slider->parentWidget(); p; p = p->parentWidget()) {
            form = qobject_cast<QFormLayout *>(p->layout());
            if (form)
                break;
        }
        if (!form)
            return false;

        QLayout *field = nullptr;
        QLabel *label = nullptr;
        for (int r = 0; r < form->rowCount(); ++r) {
            QLayoutItem *item = form->itemAt(r, QFormLayout::FieldRole);
            if (item && item->layout() &&
                item->layout()->indexOf(slider) >= 0) {
                field = item->layout();
                label = qobject_cast<QLabel *>(form->labelForField(field));
                break;
            }
        }
        if (!field || !label)
            return false;

        QSpinBox *int_spin = nullptr;
        QDoubleSpinBox *float_spin = nullptr;
        for (int i = 0; i < field->count(); ++i) {
            QWidget *w = field->itemAt(i)->widget();
            if (!w)
                continue;
            if (w->inherits("QDoubleSpinBox"))
                float_spin = static_cast<QDoubleSpinBox *>(w);
            else if (w->inherits("QSpinBox"))
                int_spin = static_cast<QSpinBox *>(w);
        }
        if (!int_spin && !float_spin)
            return false;

        const ResetSlider *match = nullptr;
        const QString text = label->text();
        for (const ResetSlider &s : g_sliders) {
            if (QString::fromUtf8(s.desc.c_str()) != text)
                continue;
            if (s.is_float && float_spin &&
                float_spin->minimum() == s.min &&
                float_spin->maximum() == s.max &&
                float_spin->suffix() ==
                    QString::fromUtf8(s.suffix.c_str()) &&
                float_spin->singleStep() == s.step) {
                match = &s;
                break;
            }
            if (!s.is_float && int_spin &&
                (double)int_spin->minimum() == s.min &&
                (double)int_spin->maximum() == s.max &&
                int_spin->suffix() ==
                    QString::fromUtf8(s.suffix.c_str()) &&
                (double)int_spin->singleStep() == s.step) {
                match = &s;
                break;
            }
        }
        if (!match)
            return false;

        if (match->is_float) {
            float_spin->setValue(match->def);
        } else {
            int_spin->setValue((int)match->def);
        }
        return true;
    }
};

static void reset_frontend_event(enum obs_frontend_event event,
                     void *)
{
    if (event != OBS_FRONTEND_EVENT_FINISHED_LOADING)
        return;

    obs_frontend_remove_event_callback(reset_frontend_event,
                       nullptr);
    qApp->installEventFilter(new SliderResetFilter());
}

void slider_reset_init(void)
{
    reset_build_table();

    if (QCoreApplication::instance())
        qApp->installEventFilter(new SliderResetFilter());
    else
        obs_frontend_add_event_callback(reset_frontend_event,
                        nullptr);
}
