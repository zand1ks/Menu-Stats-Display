#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

struct StatConfig {
    const char* settingKey;
    const char* spriteName;
    const char* statId;
    const char* idSuffix;
};

static constexpr StatConfig STATS_CONFIG[] = {
    { "show-stars",        "GJ_starsIcon_001.png",       "6",  "stars" },
    { "show-moons",        "GJ_moonsIcon_001.png",       "28", "moons" },
    { "show-secret-coins", "GJ_coinsIcon_001.png",        "8",  "secret-coins" },
    { "show-user-coins",   "GJ_coinsIcon2_001.png",       "12", "user-coins" },
    { "show-orbs",         "currencyOrbIcon_001.png",    "14", "orbs" },
    { "show-diamonds",     "GJ_diamondsIcon_001.png",    "13", "diamonds" },
    { "show-shards",       "currencyDiamondIcon_001.png","29", "shards" }
};

class $modify(MyStatsMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto winSize = CCDirector::get()->getWinSize();
        auto statsManager = GameStatsManager::sharedState();
        if (!statsManager) return true;

        auto node = CCNode::create();
        node->setID("stats-display-menu"_spr);
        node->setAnchorPoint({ 1.f, 1.f });
        node->setPosition(winSize.width - 4.f, winSize.height - 10.f);

        float yOffset = 0.f;
        const float rowHeight = 13.2f;

        for (const auto& stat : STATS_CONFIG) {
            if (!Mod::get()->getSettingValue<bool>(stat.settingKey)) continue;

            auto rowNode = CCNode::create();
            rowNode->setID(fmt::format("{}/stat-row-{}", Mod::get()->getID(), stat.idSuffix));
            rowNode->setPosition(0.f, yOffset);

            int val = statsManager->getStat(stat.statId);

            auto icon = CCSprite::createWithSpriteFrameName(stat.spriteName);
            if (icon) {
                icon->setID(fmt::format("{}/stat-icon-{}", Mod::get()->getID(), stat.idSuffix));
                icon->setScale(0.37f);
                icon->setAnchorPoint({ 0.5f, 0.5f });
                icon->setPosition({ -7.f, 0.f });
                rowNode->addChild(icon);
            }

            auto label = CCLabelBMFont::create(fmt::format("{}", val).c_str(), "bigFont.fnt");
            label->setID(fmt::format("{}/stat-label-{}", Mod::get()->getID(), stat.idSuffix));
            label->setScale(0.33f);
            label->setAnchorPoint({ 1.f, 0.5f });
            label->setPosition({ -14.f, 0.f });
            rowNode->addChild(label);

            node->addChild(rowNode);
            yOffset -= rowHeight;
        }

        this->addChild(node);
        return true;
    }

    void onEnter() {
        MenuLayer::onEnter();

        auto statsManager = GameStatsManager::sharedState();
        auto node = this->getChildByID("stats-display-menu"_spr);
        if (!statsManager || !node) return;

        for (const auto& stat : STATS_CONFIG) {
            if (!Mod::get()->getSettingValue<bool>(stat.settingKey)) continue;

            auto row = node->getChildByID(fmt::format("{}/stat-row-{}", Mod::get()->getID(), stat.idSuffix));
            if (!row) continue;

            auto label = typeinfo_cast<CCLabelBMFont*>(row->getChildByID(fmt::format("{}/stat-label-{}", Mod::get()->getID(), stat.idSuffix)));
            if (label) {
                int val = statsManager->getStat(stat.statId);
                label->setString(fmt::format("{}", val).c_str());
            }
        }
    }
};