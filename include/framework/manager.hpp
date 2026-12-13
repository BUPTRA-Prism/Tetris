#pragma once

class AssetManager;
class InputManager;

struct Manager {
    AssetManager& assetMgr;
    InputManager& inputMgr;

    Manager(AssetManager& assetMgr, InputManager& inputMgr)
        : assetMgr(assetMgr)
        , inputMgr(inputMgr) {}
};