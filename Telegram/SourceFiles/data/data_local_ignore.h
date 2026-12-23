/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "base/flat_set.h"
#include "data/data_peer_id.h"

#include <QtCore/QRegularExpression>
#include <QtCore/QStringList>
#include <optional>

namespace Data {

struct LocalIgnoreCounts {
	int messages = 0;
	int mentions = 0;

	void add(bool unread, bool mention) {
		messages += unread;
		mentions += mention;
	}

	[[nodiscard]] int visibleMessages(int total) const {
		return std::max(0, total - messages);
	}
	[[nodiscard]] bool hasVisibleMention(int total) const {
		return total > mentions;
	}
};

struct LocalIgnoreTargets {
	PeerId sender = 0;
	PeerId replyTo = 0;

	[[nodiscard]] bool matches(const base::flat_set<UserId> &users) const {
		return users.contains(peerToUser(sender))
			|| (replyTo && users.contains(peerToUser(replyTo)));
	}
};

[[nodiscard]] inline auto ParseLocalIgnoreList(
		const QString &text,
		UserId self = {})
-> std::optional<base::flat_set<UserId>> {
	static const auto separators = QRegularExpression(u"[,\\s]+"_q);
	auto result = base::flat_set<UserId>();
	for (const auto &token : text.split(separators, Qt::SkipEmptyParts)) {
		auto ok = false;
		const auto id = token.toULongLong(&ok);
		if (!ok
			|| !id
			|| id == self.bare
			|| id > PeerId::kChatTypeMask
			|| !token.front().isDigit()) {
			return std::nullopt;
		}
		result.emplace(id);
	}
	if (result.empty() && !text.trimmed().isEmpty()) {
		return std::nullopt;
	}
	return result;
}

[[nodiscard]] inline QString FormatLocalIgnoreList(
		const base::flat_set<UserId> &users) {
	auto lines = QStringList();
	for (const auto id : users) {
		lines.push_back(QString::number(id.bare));
	}
	return lines.join('\n');
}

} // namespace Data
