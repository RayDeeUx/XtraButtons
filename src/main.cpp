#include <raydeeux.pages_api/PageMenu.h>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "Utils.hpp"

using namespace geode::prelude;

class $modify(MyLevelSearchLayer, LevelSearchLayer) {
	bool init(int p0) {
		if (!LevelSearchLayer::init(p0)) return false;
		if (!Utils::modEnabled() || !Utils::getBool("hallOfFame") || p0) return true;

		CCNode* quickSearchMenu = this->getChildByIDRecursive("quick-search-menu");
		if (!quickSearchMenu) return true;

		SearchButton* hallOfFameButtonSprite = SearchButton::create("GJ_longBtn04_001.png", "Hall of Fame", .5f, "hallOfFame.png"_spr, 1.f);
		hallOfFameButtonSprite->setID("hall-of-fame-sprite"_spr);
		
		CCNode* label = hallOfFameButtonSprite->m_label;
		CCNode* icon = hallOfFameButtonSprite->m_icon;
		label->setPositionX(label->getPositionX() + 5.f);
		icon->setPositionX(icon->getPositionX() - 15.f);
		label->setID("hall-of-fame-label"_spr);
		icon->setID("hall-of-fame-icon"_spr);
		label->setScale(.35f);
		icon->setScale(.4f);

		CCMenuItemSpriteExtra* hallOfFameTabButton = CCMenuItemSpriteExtra::create(hallOfFameButtonSprite, this, menu_selector(MyLevelSearchLayer::onHallOfFame));
		hallOfFameTabButton->setID("hall-of-fame-button"_spr);

		RowLayout* layout = RowLayout::create();
		layout->setGrowCrossAxis(true)->setCrossAxisOverflow(false)->setAxisAlignment(AxisAlignment::Center)->setCrossAxisAlignment(AxisAlignment::Center)->ignoreInvisibleChildren(true);

		quickSearchMenu->setContentSize({365, 116});
		quickSearchMenu->ignoreAnchorPointForPosition(false);
		quickSearchMenu->setPosition({quickSearchMenu->getPosition().x, (CCDirector::get()->getWinSize().height / 2.f) + 28});
		quickSearchMenu->setLayout(layout);
		quickSearchMenu->addChild(hallOfFameTabButton);

		static_cast<PageMenu*>(quickSearchMenu)->setPaged(9, PageOrientation::HORIZONTAL, 422);

		return true;
	}

	void onHallOfFame(CCObject* sender) {
		if (!Utils::modEnabled()) return;
		CCScene* scene = CCScene::create();
		scene->addChild(LevelBrowserLayer::create(GJSearchObject::create(SearchType::HallOfFame)));
		CCDirector::get()->pushScene(CCTransitionFade::create(.5f, scene));
	}
};

class $modify(MyMenuLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) return false;

		if (!Utils::modEnabled()) return true;
		CCNode* bottomMenu = this->getChildByID("bottom-menu");
		if (!bottomMenu) return true;

		if (Utils::getBool("moreGames")) {
			CCLabelBMFont* moreGamesLabel = CCLabelBMFont::create("More\nGames", "goldFont.fnt");
			moreGamesLabel->setAlignment(kCCTextAlignmentCenter);
			CircleButtonSprite* moreGamesSprite = CircleButtonSprite::create(moreGamesLabel, CircleBaseColor::Green, CircleBaseSize::MediumAlt);
			CCMenuItemSpriteExtra* moreGamesButton = CCMenuItemSpriteExtra::create(moreGamesSprite, this, menu_selector(MyMenuLayer::onMyMoreGames));
			moreGamesButton->setID("more-games-button"_spr);
			bottomMenu->addChild(moreGamesButton);
		}

		if (Utils::getBool("news")) {
			CCLabelBMFont* gdNewsLabel = CCLabelBMFont::create("RobTop\nNews", "goldFont.fnt");
			gdNewsLabel->setAlignment(kCCTextAlignmentCenter);
			CircleButtonSprite* gdNewsSprite = CircleButtonSprite::create(gdNewsLabel, CircleBaseColor::Green, CircleBaseSize::MediumAlt);
			CCMenuItemSpriteExtra* gdNewsButton = CCMenuItemSpriteExtra::create(gdNewsSprite, this, menu_selector(MyMenuLayer::onNews));
			gdNewsButton->setID("news-button"_spr);
			bottomMenu->addChild(gdNewsButton);
		}

		bottomMenu->updateLayout();

		return true;
	}
	void onMyMoreGames(CCObject*) {
		GJDropDownLayer* gjddl = GJDropDownLayer::create("RobTop Games");
		CCLabelBMFont* label = CCLabelBMFont::create("Nothing here yet... sorry :(", "bigFont.fnt");
		label->setScale(.6);
		gjddl->m_mainLayer->addChild(label);
		label->setPosition(gjddl->m_mainLayer->getContentSize() / 2.f);
		CCScene::get()->addChild(gjddl);
		gjddl->showLayer(GameManager::get()->getGameVariable(GameVar::FastMenu));
	}
};
