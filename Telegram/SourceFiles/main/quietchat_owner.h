#pragma once

#include <QtCore/QByteArray>
#include <QtCore/QCryptographicHash>

namespace Main {

[[nodiscard]] inline bool IsQuietChatOwner(quint64 id, bool testMode) {
	return !testMode
		&& id > 0
		&& QCryptographicHash::hash(
			QByteArray::number(id),
			QCryptographicHash::Sha256).toHex() == QUIETCHAT_OWNER_SHA256;
}

} // namespace Main
