/**
    This plugin can be used for common player customizations
 */

#include "Channel.h"
#include "ChannelMgr.h"
#include "Chat.h"
#include "Configuration/Config.h"
#include "Player.h"
#include "ScriptMgr.h"

class LoginChat : public PlayerScript{
public:

    LoginChat() : PlayerScript("LoginChat", {
        PLAYERHOOK_ON_LOGIN
    }) { }

    void OnPlayerLogin(Player* player) override
    {
        std::string channelName = sConfigMgr->GetOption<std::string>("LoginChat.name", "world");
        QueryResult result = CharacterDatabase.Query("SELECT channelId FROM channels WHERE name = '{}'", channelName.c_str());

        if (!result)
            return;

    	if (Channel* channel = sChannelMgr.GetOrCreateChannel(player->GetTeamId(), channelName, 0))
            channel->JoinChannel(player, "");

    		cMgr->LoadChannels();
        }

    }
};

void Addmod_chat_loginScripts() {
    new LoginChat();
}

