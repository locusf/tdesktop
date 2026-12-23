/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "scheme.h"
#include "data/data_local_ignore.h"
#include "main/quietchat_owner.h"

#include <cstdio>

int main() {
	if (!Main::IsQuietChatOwner(5000000001, false)
		|| Main::IsQuietChatOwner(5000000001, true)
		|| Main::IsQuietChatOwner(705032705, false)
		|| Main::IsQuietChatOwner(0, false)) {
		std::fprintf(stderr, "Incorrect QuietChat account authorization.\n");
		return 1;
	}
	auto hidden = Data::LocalIgnoreCounts();
	hidden.add(true, true);
	hidden.add(true, false);
	if (hidden.visibleMessages(3) != 1
		|| hidden.visibleMessages(1) != 0
		|| hidden.hasVisibleMention(1)
		|| !hidden.hasVisibleMention(2)) {
		std::fprintf(stderr, "Incorrect mixed chat badges.\n");
		return 1;
	}
	hidden.add(false, true);
	if (hidden.visibleMessages(3) != 1 || hidden.hasVisibleMention(2)) {
		std::fprintf(stderr, "Mention state must be independent of reads.\n");
		return 1;
	}
	const auto users = Data::ParseLocalIgnoreList(
		u"42, 5000000001\n42\t0017"_q);
	if (!users
		|| users->size() != 3
		|| !users->contains(peerToUser(peerFromUser(UserId(5000000001))))
		|| users->contains(peerToUser(peerFromChannel(ChannelId(42))))
		|| Data::FormatLocalIgnoreList(*users) != u"17\n42\n5000000001"_q
		|| Data::ParseLocalIgnoreList(Data::FormatLocalIgnoreList(*users))
			!= users) {
		std::fprintf(stderr, "Failed to round-trip numeric user IDs.\n");
		return 1;
	}
	for (const auto &invalid : {
			u"1,0"_q,
			u"-42"_q,
			u"+42"_q,
			u"1 @name"_q,
			u"2, 42x"_q,
			u",,"_q,
			u"281474976710656"_q,
			u"18446744073709551616"_q,
			u"1,123"_q }) {
		if (Data::ParseLocalIgnoreList(invalid, UserId(123))) {
			std::fprintf(stderr, "Accepted invalid ID list.\n");
			return 1;
		}
	}
	const auto cleared = Data::ParseLocalIgnoreList(u" \n "_q);
	if (!cleared || !cleared->empty()) {
		std::fprintf(stderr, "Could not clear the ignore list.\n");
		return 1;
	}
	const auto ignored = peerFromUser(UserId(42));
	const auto other = peerFromUser(UserId(88));
	const auto reply = Data::LocalIgnoreTargets{ other, ignored };
	if (!reply.matches(*users)
		|| reply.matches(*cleared)
		|| !Data::LocalIgnoreTargets{ ignored, other }.matches(*users)
		|| Data::LocalIgnoreTargets{ other, {} }.matches(*users)
		|| Data::LocalIgnoreTargets{ UserId(99), other }.matches(*users)
		|| Data::LocalIgnoreTargets{ other, ChannelId(42) }.matches(*users)) {
		std::fprintf(stderr, "Failed to match direct replies by user ID.\n");
		return 1;
	}
	return 0;
}
