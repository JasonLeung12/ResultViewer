#pragma once
#include "MessageType.h"
#include <vector>


class IMessageClient
{
public:
	virtual void ReceiveMessage(const MessageType type, const MessageArges args) = 0;
}

class IMessageCenter
{
public:
	static IMessageCenter& GetInstance()
	{
		static IMessageCenter instance;
		return instance;
	}

	~IMessageCenter()
	{
		clients.clear();
	}

	void registerClient(IMessageClient* client)
	{
		if (std::find(clients.begin(),clients.end(), client) == clients.end())
		{
			clients.push_back(client);
		}
	}

	void unRegisterClient(IMessageClient* client)
	{
		auto it = std::find(clients.begin(), clients.end(), client);
		if (it != clients.end())
		{
			clients.erase(it);
		}
	}

	void onNotify(IMessageCenter* sender, const MessageType type, const MessageArges args)
	{
		if(m_using)
			return;
		m_using = true;
		for (auto client : clients)
		{
			if(client == sender)
			{
				client->ReceiveMessage(type, args);
			}
		}
		m_using = false;
	}
private:
	bool m_using = false;
	std::vector<IMessageClient*> clients;
};