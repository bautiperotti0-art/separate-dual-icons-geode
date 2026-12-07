#include "Macros.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/ProfilePage.hpp>

using namespace geode::prelude;

class $modify(MyProfilePage, ProfilePage) {
    struct Fields {
        bool hasLoaded = false;
        CCObject* origShipTarget = nullptr;
        SEL_MenuHandler origShipSelector = nullptr;
    };

    void onCustomToggleShip(CCObject* sender) {
        if (m_fields->origShipTarget && m_fields->origShipSelector) {
            (m_fields->origShipTarget->*m_fields->origShipSelector)(sender);
        }

        auto ship = static_cast<SimplePlayer*>(static_cast<CCMenuItemSprite*>(sender)->getNormalImage());
        auto GM = GameManager::get();

        if (SDI_GET_VALUE(bool, "2pselected", false)) {
            switch (sender->getTag()) {
                case 1:
                    ship->updatePlayerFrame(SDI_GET_VALUE(int64_t, "ship", 1), IconType::Ship);
                    break;
                case 8:
                    ship->updatePlayerFrame(SDI_GET_VALUE(int64_t, "jetpack", 1), IconType::Jetpack);
                    break;
            }
        } else {
            switch (sender->getTag()) {
                case 1:
                    ship->updatePlayerFrame(GM->getPlayerShip(), IconType::Ship);
                    break;
                case 8:
                    ship->updatePlayerFrame(GM->getPlayerJetpack(), IconType::Jetpack);
                    break;
            }
        }
    }

    SimplePlayer* getPlayer(CCNode* node) {
        return findFirstChildRecursive<SimplePlayer>(node, [](auto) { return true; });
    }
    void on2PToggle(CCObject* sender) {
        auto GM = GameManager::get();
        auto menu = m_mainLayer->getChildByID("player-menu");
        auto shipType = (IconType)menu->getChildByID("player-ship")->getTag();
        auto cube = getPlayer(menu->getChildByID("player-icon"));
        auto ship = getPlayer(menu->getChildByID("player-ship"));
        auto ball = getPlayer(menu->getChildByID("player-ball"));
        auto ufo = getPlayer(menu->getChildByID("player-ufo"));
        auto wave = getPlayer(menu->getChildByID("player-wave"));
        auto robot = getPlayer(menu->getChildByID("player-robot"));
        auto spider = getPlayer(menu->getChildByID("player-spider"));
        auto swing = getPlayer(menu->getChildByID("player-swing"));
        auto jetpack = menu->getChildByID("player-jetpack") ? getPlayer(menu->getChildByID("player-jetpack")) : nullptr;

        auto applyStyle = [&](SimplePlayer* p, int frame, IconType type, int c1, int c2, int glowIdx, bool hasGlow) {
            if (!p) return;
            p->updatePlayerFrame(frame, type);
            p->setColor(GM->colorForIdx(c1));
            p->setSecondColor(GM->colorForIdx(c2));
            p->enableCustomGlowColor(GM->colorForIdx(glowIdx == -1 ? 0 : glowIdx));
            p->m_hasGlowOutline = hasGlow;
            p->updateColors();
        };

        if (static_cast<CCMenuItemToggler*>(sender)->isOn()) {
            SDI_SET_VALUE(bool, "2pselected", false);
            int c1 = GM->getPlayerColor(), c2 = GM->getPlayerColor2(), gl = GM->getPlayerGlowColor();
            bool hg = GM->getPlayerGlow();

            applyStyle(cube, GM->getPlayerFrame(), IconType::Cube, c1, c2, gl, hg);
            if (jetpack) {
                applyStyle(ship, GM->getPlayerShip(), IconType::Ship, c1, c2, gl, hg);
                applyStyle(jetpack, GM->getPlayerJetpack(), IconType::Jetpack, c1, c2, gl, hg);
            } else {
                applyStyle(ship, shipType == IconType::Ship ? GM->getPlayerShip() : GM->getPlayerJetpack(), shipType, c1, c2, gl, hg);
            }
            applyStyle(ball, GM->getPlayerBall(), IconType::Ball, c1, c2, gl, hg);
            applyStyle(ufo, GM->getPlayerBird(), IconType::Ufo, c1, c2, gl, hg);
            applyStyle(wave, GM->getPlayerDart(), IconType::Wave, c1, c2, gl, hg);
            applyStyle(robot, GM->getPlayerRobot(), IconType::Robot, c1, c2, gl, hg);
            applyStyle(spider, GM->getPlayerSpider(), IconType::Spider, c1, c2, gl, hg);
            applyStyle(swing, GM->getPlayerSwing(), IconType::Swing, c1, c2, gl, hg);
        } else {
            SDI_SET_VALUE(bool, "2pselected", true);
            int c1 = SDI_GET_VALUE(int64_t, "color1", 0), c2 = SDI_GET_VALUE(int64_t, "color2", 0), gl = SDI_GET_VALUE(int64_t, "colorglow", 0);
            bool hg = SDI_GET_VALUE(bool, "glow", false);

            applyStyle(cube, SDI_GET_VALUE(int64_t, "cube", 1), IconType::Cube, c1, c2, gl, hg);
            if (jetpack) {
                applyStyle(ship, SDI_GET_VALUE(int64_t, "ship", 1), IconType::Ship, c1, c2, gl, hg);
                applyStyle(jetpack, SDI_GET_VALUE(int64_t, "jetpack", 1), IconType::Jetpack, c1, c2, gl, hg);
            } else {
                applyStyle(ship, shipType == IconType::Ship ? SDI_GET_VALUE(int64_t, "ship", 1) : SDI_GET_VALUE(int64_t, "jetpack", 1), shipType, c1, c2, gl, hg);
            }
            applyStyle(ball, SDI_GET_VALUE(int64_t, "roll", 1), IconType::Ball, c1, c2, gl, hg);
            applyStyle(ufo, SDI_GET_VALUE(int64_t, "bird", 1), IconType::Ufo, c1, c2, gl, hg);
            applyStyle(wave, SDI_GET_VALUE(int64_t, "dart", 1), IconType::Wave, c1, c2, gl, hg);
            applyStyle(robot, SDI_GET_VALUE(int64_t, "robot", 1), IconType::Robot, c1, c2, gl, hg);
            applyStyle(spider, SDI_GET_VALUE(int64_t, "spider", 1), IconType::Spider, c1, c2, gl, hg);
            applyStyle(swing, SDI_GET_VALUE(int64_t, "swing", 1), IconType::Swing, c1, c2, gl, hg);
        }
    }
    void loadPageFromUserInfo(GJUserScore* p0) {
        ProfilePage::loadPageFromUserInfo(p0);
        SDI_SET_VALUE(bool, "2pselected", false);
        auto GM = GameManager::get();

        if (this->m_ownProfile) {
            if (auto menu = m_mainLayer->getChildByID("player-menu")) {
                int glowidx = GM->getPlayerGlowColor();
                if (glowidx == -1) glowidx = 0;

                auto initIcon = [&](CCNode* parent, int frame, IconType type) {
                    if (auto player = getPlayer(parent)) {
                        player->updatePlayerFrame(frame, type);
                        player->setColor(GM->colorForIdx(GM->getPlayerColor()));
                        player->setSecondColor(GM->colorForIdx(GM->getPlayerColor2()));
                        player->enableCustomGlowColor(GM->colorForIdx(glowidx));
                        player->m_hasGlowOutline = GM->getPlayerGlow();
                        player->updateColors();
                    }
                };

                                if (auto shipBtn = typeinfo_cast<CCMenuItemSpriteExtra*>(menu->getChildByID("player-ship"))) {
                    if (!m_fields->origShipSelector) {
                        m_fields->origShipTarget = shipBtn->m_pListener;
                        m_fields->origShipSelector = shipBtn->m_pfnSelector;
                        shipBtn->setTarget(this, menu_selector(MyProfilePage::onCustomToggleShip));
                    }
                    initIcon(shipBtn, GM->getPlayerShip(), IconType::Ship);
                }


                initIcon(menu->getChildByID("player-icon"), GM->getPlayerFrame(), IconType::Cube);
                initIcon(menu->getChildByID("player-ball"), GM->getPlayerBall(), IconType::Ball);
                initIcon(menu->getChildByID("player-ufo"), GM->getPlayerBird(), IconType::Ufo);
                initIcon(menu->getChildByID("player-wave"), GM->getPlayerDart(), IconType::Wave);
                initIcon(menu->getChildByID("player-robot"), GM->getPlayerRobot(), IconType::Robot);
                initIcon(menu->getChildByID("player-spider"), GM->getPlayerSpider(), IconType::Spider);
                initIcon(menu->getChildByID("player-swing"), GM->getPlayerSwing(), IconType::Swing);
            }
        }

        if (this->m_ownProfile && !m_fields->hasLoaded) {
            m_fields->hasLoaded = true;
            if (auto menu = m_mainLayer->getChildByID("left-menu")) {
                menu->setContentHeight(menu->getContentHeight() * 2);
                menu->setPositionY(menu->getPositionY() - menu->getContentHeight() / 4);

                auto label = CCLabelBMFont::create("2P", "bigFont.fnt");
                auto sprite2POff = CircleButtonSprite::create(label, CircleBaseColor::Green, CircleBaseSize::Medium);
                sprite2POff->setScale(0.7f);
                auto sprite2POn = CircleButtonSprite::create(label, CircleBaseColor::Cyan, CircleBaseSize::Medium);
                sprite2POn->setScale(0.7f);

                auto toggler = CCMenuItemToggler::create(sprite2POff, sprite2POn, this, menu_selector(MyProfilePage::on2PToggle));
                toggler->setID("2p-toggler");
                menu->addChild(toggler);
                menu->updateLayout();
            }
        }
    }
};
