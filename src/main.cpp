#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <algorithm>
#include <cstdlib>
#include <unordered_set>
#include <vector>

using namespace geode::prelude;

class $modify(DecoEditor, LevelEditorLayer) {
    struct Fields {
        std::vector<Ref<GameObject>> deco;
    };
};

static void poner(std::string& s, int id, float col, float fila,
                  float tam, float rot, int canal) {
    s += fmt::format("1,{},2,{},3,{},6,{},32,{},21,{},24,-3,121,1;",
        id, col * 30 + 15, fila * 30 + 15, rot, tam, canal);
}

// Forma con un halo translucido detras
static void brillo(std::string& s, float col, float fila,
                   float tam, float rot) {
    poner(s, 1, col, fila, tam * 1.7f, rot, 12);
    poner(s, 1, col, fila, tam, rot, 10);
}

static void color(std::string& s, int n, int canal, const int* c,
                  float opacidad, int mezcla) {
    s += fmt::format("1,899,2,15,3,{},7,{},8,{},9,{},10,0,23,{},35,{},17,{};",
        465 + n * 30, c[0], c[1], c[2], canal, opacidad, mezcla);
}

class $modify(DecoPause, EditorPauseLayer) {
    void customSetup() {
        EditorPauseLayer::customSetup();

        auto win = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});

        const char* nombres[11] = {"Neon", "Void", "Glow", "Hielo", "Fuego",
            "Sangre", "Futurista", "Espacio", "Solar", "Bosque", "Quitar"};
        for (int i = 0; i < 11; i++) {
            auto boton = CCMenuItemSpriteExtra::create(
                ButtonSprite::create(nombres[i]), this,
                menu_selector(DecoPause::onBoton));
            boton->setTag(i);
            boton->setScale(0.45f);
            boton->m_baseScale = 0.45f;
            boton->setPosition({win.width / 2 - 170.f + (i % 6) * 68.f,
                                40.f - (i / 6) * 22.f});
            menu->addChild(boton);
        }
        this->addChild(menu, 100);
    }

    void quitar() {
        auto editor = static_cast<DecoEditor*>(m_editorLayer);
        std::unordered_set<GameObject*> existentes;
        for (auto obj : CCArrayExt<GameObject*>(editor->m_objects)) {
            existentes.insert(obj);
        }
        for (auto& obj : editor->m_fields->deco) {
            if (existentes.count(obj.data())) editor->removeObject(obj, true);
        }
        editor->m_fields->deco.clear();
    }

    void onBoton(CCObject* sender) {
        int tema = sender->getTag();
        this->quitar();
        if (tema == 10) return;

        auto editor = static_cast<DecoEditor*>(m_editorLayer);
        float maxX = 0.f;
        for (auto obj : CCArrayExt<GameObject*>(editor->m_objects)) {
            maxX = std::max(maxX, obj->getPositionX());
        }
        int fin = std::min(static_cast<int>(maxX / 30.f) + 10, 1500);

        // fondo, suelo, color principal, color secundario
        int paleta[10][4][3] = {
            {{10,0,25}, {25,0,50}, {0,255,230}, {255,0,200}},
            {{0,0,0}, {10,10,10}, {255,255,255}, {60,60,60}},
            {{15,10,45}, {30,20,80}, {130,220,255}, {120,90,255}},
            {{40,110,170}, {20,70,130}, {230,250,255}, {110,200,240}},
            {{60,5,0}, {30,0,0}, {255,190,40}, {200,50,0}},
            {{35,0,0}, {15,0,0}, {255,30,30}, {110,0,0}},
            {{5,20,35}, {10,35,55}, {60,255,200}, {30,110,160}},
            {{5,5,20}, {20,20,50}, {220,220,255}, {100,60,180}},
            {{230,150,50}, {110,65,20}, {255,235,150}, {160,95,30}},
            {{20,60,40}, {30,45,20}, {150,230,90}, {40,110,50}}
        };
        std::string s;
        color(s, 0, 1000, paleta[tema][0], 1.f, 0);
        color(s, 1, 1001, paleta[tema][1], 1.f, 0);
        color(s, 2, 10, paleta[tema][2], 1.f, 0);
        color(s, 3, 11, paleta[tema][3], 1.f, 0);
        color(s, 4, 12, paleta[tema][2], 0.25f, 1);

        for (int c = 0; c < fin; c += 2) {
            if (tema == 0) { // Neon
                if (c % 8 == 0) {
                    brillo(s, c, 7, 2.f, 45);
                    poner(s, 1, c, 7, 1.5f, 45, 1000);
                    brillo(s, c + 4, 4, 0.6f, 45);
                }
                brillo(s, c, 11, 0.4f, 0);
            } else if (tema == 1) { // Void
                if (c % 10 == 0) {
                    poner(s, 1, c, 6 + c % 4, 2.6f, 45, 11);
                    poner(s, 1, c, 6 + c % 4, 2.3f, 45, 1000);
                }
                if (c % 6 == 0) poner(s, 1, c, 3 + (c * 5) % 9, 0.12f, 0, 10);
            } else if (tema == 2) { // Glow
                brillo(s, c, 3 + (c * 7) % 9, 0.25f + (c % 3) * 0.15f, 45);
                if (c % 12 == 0) brillo(s, c, 8, 1.6f, 45);
            } else if (tema == 3) { // Hielo
                poner(s, 8, c, 11, 1.f + (c % 3) * 0.6f, 180, 11);
                brillo(s, c, 3 + (c * 7) % 7, 0.2f, 45);
            } else if (tema == 4) { // Fuego
                int alto = 1 + (c * 7 / 2) % 4;
                for (int f = 0; f < alto; f++) poner(s, 1, c, f, 1.6f, 0, 11);
                poner(s, 8, c, alto, 1.4f, 0, 10);
                brillo(s, c + 1, 5 + (c * 5) % 7, 0.2f, 45);
            } else if (tema == 5) { // Sangre
                poner(s, 8, c, 11, 1.2f + (c % 5) * 0.4f, 180, 11);
                poner(s, 8, c, 0, 0.8f + (c % 3) * 0.5f, 0, 11);
                if (c % 18 == 6) {
                    poner(s, 88, c, 7, 2.2f, 0, 11);
                    brillo(s, c, 7, 0.7f, 45);
                }
            } else if (tema == 6) { // Futurista
                poner(s, 1, c, 2 + (c / 8) % 2, 0.15f, 0, 10);
                poner(s, 1, c, 9 + (c / 6) % 2, 0.15f, 0, 10);
                if (c % 14 == 0) {
                    for (int f = 3; f < 9; f++) poner(s, 1, c, f, 0.3f, 0, 11);
                    brillo(s, c, 6, 1.f, 45);
                }
            } else if (tema == 7) { // Espacio
                brillo(s, c, 3 + (c * 7) % 11, 0.12f + (c % 3) * 0.06f, 45);
                if (c % 24 == 8) poner(s, 88, c, 7 + c % 4, 1.8f, 0, 11);
            } else if (tema == 8) { // Solar
                int paso = c % 32;
                if (paso <= 12) {
                    int alto = 4 - std::abs(paso - 6) / 2;
                    for (int f = 0; f < alto; f++) poner(s, 1, c, f, 2.f, 0, 11);
                }
                if (paso == 18 || paso == 24) {
                    for (int f = 0; f < 6; f++) poner(s, 1, c, f, 0.7f, 0, 11);
                    brillo(s, c, 6, 1.2f, 0);
                }
                if (paso == 6) {
                    brillo(s, c, 9, 2.4f, 0);
                    brillo(s, c, 9, 2.4f, 45);
                }
            } else { // Bosque
                if (c % 6 == 0) {
                    int alto = 2 + (c / 6) % 3;
                    for (int f = 0; f < alto; f++) poner(s, 1, c, f, 0.6f, 0, 11);
                    poner(s, 1, c, alto, 2.f, 45, 11);
                    poner(s, 1, c, alto + 1, 1.3f, 45, 10);
                }
                brillo(s, c + 1, 6 + (c * 5) % 6, 0.12f, 45);
            }
        }

        auto creados = editor->createObjectsFromString(s, false, false);
        if (creados) {
            for (auto obj : CCArrayExt<GameObject*>(creados)) {
                editor->m_fields->deco.push_back(obj);
            }
        }
        Notification::create("Decoracion lista")->show();
    }
};
