#include <Geode/Geode.hpp>
#include <Geode/modify/LevelBrowserLayer.hpp>
#include <algorithm>
#include <vector>

using namespace geode::prelude;

class $modify(RecentSortBrowserLayer, LevelBrowserLayer) {
    struct Fields {
        bool m_sortByRecent = false;
        CCMenuItemSpriteExtra* m_sortBtn = nullptr;
    };

    bool init(GJSearchObject* object) {
        if (!LevelBrowserLayer::init(object)) {
            return false;
        }

        auto spr = ButtonSprite::create("Recent: OFF", "goldFont.fnt", "GJ_button_04.png", 0.6f);
        spr->setScale(0.65f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(RecentSortBrowserLayer::onToggleRecentSort)
        );
        btn->setID("recent-sort-btn"_spr);
        m_fields->m_sortBtn = btn;

        if (auto leftMenu = this->getChildByID("left-menu")) {
            leftMenu->addChild(btn);
            leftMenu->updateLayout();
        } else {
            auto menu = CCMenu::create();
            menu->setPosition({ 45.f, 160.f });
            menu->addChild(btn);
            this->addChild(menu);
        }

        return true;
    }

    void onToggleRecentSort(CCObject*) {
        m_fields->m_sortByRecent = !m_fields->m_sortByRecent;

        auto label = m_fields->m_sortByRecent ? "Recent: ON" : "Recent: OFF";
        auto bg = m_fields->m_sortByRecent ? "GJ_button_01.png" : "GJ_button_04.png";
        auto newSpr = ButtonSprite::create(label, "goldFont.fnt", bg, 0.6f);
        newSpr->setScale(0.65f);
        m_fields->m_sortBtn->setNormalImage(newSpr);

        if (m_searchObject) {
            this->loadPage(m_searchObject);
        }
    }

    void loadLevelsFinished(cocos2d::CCArray* levels, char const* key, int type) {
        if (m_fields->m_sortByRecent && levels && levels->count() > 1) {
            std::vector<GJGameLevel*> sortedLevels;
            for (auto* lvl : CCArrayExt<GJGameLevel*>(levels)) {
                sortedLevels.push_back(lvl);
            }

            std::sort(sortedLevels.begin(), sortedLevels.end(), [](GJGameLevel* a, GJGameLevel* b) {
                return a->m_levelID.value() > b->m_levelID.value();
            });

            auto newArray = CCArray::create();
            for (auto* lvl : sortedLevels) {
                newArray->addObject(lvl);
            }

            LevelBrowserLayer::loadLevelsFinished(newArray, key, type);
            return;
        }

        LevelBrowserLayer::loadLevelsFinished(levels, key, type);
    }
};
