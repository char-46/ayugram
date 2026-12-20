// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @char46, 2026
#include "ayu/ui/settings/settings_backends.h"

#include "ayu/ayu_settings.h"
#include "ayu/ui/settings/settings_main.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "ayu/ui/settings/settings_ayu_utils.h"
#include "backend/backend.h"
#include "core/application.h"
#include "core/file_utilities.h"
#include "lang/lang_keys.h"
#include "main/main_domain.h"
#include "ui/boxes/confirm_box.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"

#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

#include <QtCore/QFile>

namespace Settings {

using namespace Builder;

namespace {

constexpr auto kMaxBackendConfigSize = 1024 * 1024;

[[nodiscard]] rpl::producer<QString> Plain(QString text) {
	return rpl::single(std::move(text));
}

[[nodiscard]] QString BackendName(const Backend::Info &info) {
	return info.displayName.isEmpty() ? info.id : info.displayName;
}

[[nodiscard]] QString Describe(const Backend::Info &info) {
	auto result = u"api_id %1"_q.arg(info.apiId);
	if (!info.dcOptions.empty()) {
		result += u" · %1 DC"_q.arg(int(info.dcOptions.size()));
	}
	return result;
}

void ImportList(
	not_null<Window::SessionController*> controller,
	const QByteArray &json) {
	const auto parsed = Backend::FromJson(json);
	if (parsed.empty()) {
		controller->showToast(u"No backend found in this data."_q);
		return;
	}
	auto &settings = AyuSettings::getInstance();
	auto list = settings.backends();
	auto added = 0;
	for (const auto &info : parsed) {
		if (Backend::IsValid(info)) {
			list = Backend::Upsert(list, info);
			++added;
		}
	}
	if (added == 0) {
		controller->showToast(u"Every backend in this data is incomplete."_q);
		return;
	}
	settings.setBackends(list);
	controller->showToast(u"Added %1 backend(s)."_q.arg(added));
}

void ImportFromFile(not_null<Window::SessionController*> controller) {
	const auto open = crl::guard(controller, [=](FileDialog::OpenResult &&result) {
		auto content = std::move(result.remoteContent);
		if (content.isEmpty() && !result.paths.isEmpty()) {
			auto file = QFile(result.paths.front());
			if (file.size() <= kMaxBackendConfigSize
				&& file.open(QIODevice::ReadOnly)) {
				content = file.readAll();
			}
		}
		ImportList(controller, content);
	});
	FileDialog::GetOpenPath(
		Core::App().getFileDialogParent(),
		u"Import backend"_q,
		u"JSON (*.json);;"_q + FileDialog::AllFilesFilter(),
		std::move(open));
}

void ShowPasteBox(not_null<Window::SessionController*> controller) {
	auto box = Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(u"Add backend from JSON"_q);
		box->setWidth(st::boxWideWidth);
		const auto field = box->addRow(object_ptr<Ui::InputField>(
			box,
			st::defaultInputField,
			Plain(u"Paste backend JSON"_q)));
		field->setMaxLength(kMaxBackendConfigSize);
		box->addButton(u"Add"_q, [=] {
			const auto json = field->getLastText().toUtf8();
			if (json.isEmpty()) {
				return;
			}
			box->closeBox();
			ImportList(controller, json);
		});
		box->addButton(tr::lng_cancel(), [=] {
			box->closeBox();
		});
	});
	controller->show(std::move(box));
}

void ConfirmRemove(
	not_null<Window::SessionController*> controller,
	const QString &id) {
	const auto confirmed = crl::guard(controller, [=](Fn<void()> &&close) {
		auto &settings = AyuSettings::getInstance();
		settings.setBackends(Backend::Remove(settings.backends(), id));
		controller->showToast(u"Backend removed."_q);
		close();
	});
	controller->show(Ui::MakeConfirmBox({
		.text = Plain(u"Remove this backend? Accounts that already use it keep their credentials."_q),
		.confirmed = std::move(confirmed),
		.confirmText = tr::lng_box_delete(),
	}));
}

[[nodiscard]] std::vector<QString> OptionNames(const Backend::List &list) {
	auto result = std::vector<QString>{ Backend::Official().displayName };
	for (const auto &info : list) {
		result.push_back(BackendName(info));
	}
	return result;
}

[[nodiscard]] int OptionIndex(const Backend::List &list, const QString &id) {
	auto index = 0;
	for (const auto &info : list) {
		++index;
		if (info.id == id) {
			return index;
		}
	}
	return 0;
}

// Fills one page's worth of rows. The page is rebuilt on every change so
// the rows always show the stored list and the selected default.
void FillRows(
	not_null<Ui::VerticalLayout*> rows,
	not_null<Window::SessionController*> controller) {
	auto &settings = AyuSettings::getInstance();
	const auto list = settings.backends();

	AddSubsectionTitle(rows, Plain(u"Default backend for new accounts"_q));
	AddChooseButtonWithIconAndRightText(
		rows,
		controller,
		OptionIndex(list, settings.defaultBackendId()),
		OptionNames(list),
		Plain(u"Backend"_q),
		Plain(u"Choose backend"_q),
		st::menuIconPremium,
		[](int index) {
			auto &s = AyuSettings::getInstance();
			const auto size = int(s.backends().size());
			s.setDefaultBackendId(
				(index > 0 && index <= size)
					? s.backends()[index - 1].id
					: QString());
		});

	AddButtonWithIcon(
		rows,
		Plain(u"Add account with the default backend"_q),
		st::settingsButton,
		{ &st::menuIconAddAccount }
	)->setClickedCallback([=] {
		Core::App().setActivePrimaryWindow(&controller->window());
		Core::App().domain().addActivated(MTP::Environment{});
	});

	if (!list.empty()) {
		AddSkip(rows);
		AddDividerText(rows, Plain(u"Custom backends"_q));
	}
	for (const auto &info : list) {
		const auto name = BackendName(info);
		const auto isDefault = (info.id == settings.defaultBackendId());
		const auto button = AddButtonWithIcon(
			rows,
			Plain(isDefault
				? u"%1  (default)"_q.arg(name)
				: u"Use %1 for new accounts"_q.arg(name)),
			st::settingsButton,
			{ &st::menuIconPremium });
		button->setClickedCallback([id = info.id] {
			AyuSettings::getInstance().setDefaultBackendId(id);
		});
		AddButtonWithIcon(
			rows,
			Plain(u"Remove %1  (%2)"_q.arg(name, Describe(info))),
			st::settingsAttentionButton,
			{ &st::menuIconDelete }
		)->setClickedCallback([=, id = info.id] {
			ConfirmRemove(controller, id);
		});
	}

	AddSkip(rows);
	AddDividerText(rows, Plain(
		u"A backend is a JSON object with id, displayName, apiId, apiHash "
		u"and an optional dcOptions list (id, ip, port, media)."_q));
	AddButtonWithIcon(
		rows,
		Plain(u"Add backend from JSON"_q),
		st::settingsButton,
		{ &st::menuIconExport }
	)->setClickedCallback([=] {
		ShowPasteBox(controller);
	});
	AddButtonWithIcon(
		rows,
		Plain(u"Import backend from file"_q),
		st::settingsButton,
		{ &st::menuIconImportTheme }
	)->setClickedCallback([=] {
		ImportFromFile(controller);
	});
}

} // namespace

rpl::producer<QString> AyuBackends::title() {
	return rpl::single(u"Backends"_q);
}

AyuBackends::AyuBackends(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void AyuBackends::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);

	const auto rebuild = crl::guard(this, [=] {
		FillRows(content, controller());
		Ui::ResizeFitChild(this, content);
	});

	// Rows are rebuilt whenever the list or the default changes.
	const auto clear = [=] {
		content->clear();
	};

	auto &settings = AyuSettings::getInstance();
	settings.backendsChanges(
	) | rpl::on_next([=](const Backend::List &) {
		clear();
		rebuild();
	}, lifetime());
	settings.defaultBackendIdChanges(
	) | rpl::on_next([=](const QString &) {
		clear();
		rebuild();
	}, lifetime());

	rebuild();
}

Type AyuBackendsId() {
	return AyuBackends::Id();
}

} // namespace Settings

} // namespace

namespace {

[[nodiscard]] rpl::producer<QString> Title() {
	return rpl::single(u"Backends"_q);
}

const auto kMeta = BuildHelper({
	.id = AyuBackends::Id(),
	.parentId = AyuMain::Id(),
	.title = &Title,
	.icon = &st::menuIconIpAddress,
}, [](SectionBuilder &builder) {
	builder.add([](const BuildContext &ctx) {
		v::match(ctx, [&](const WidgetContext &wctx) {
			const auto container = wctx.container;
			const auto controller = wctx.controller;
			FillRows(container, controller);
			auto &settings = AyuSettings::getInstance();
			// Rows are rebuilt whenever the list or the default changes.
			const auto refresh = [=] {
				container->clear();
				FillRows(container, controller);
			};
			settings.backendsChanges(
			) | rpl::on_next([=](const Backend::List &) {
				refresh();
			}, container->lifetime());
			settings.defaultBackendIdChanges(
			) | rpl::on_next([=](const QString &) {
				refresh();
			}, container->lifetime());
		}, [&](const SearchContext &sctx) {
			sctx.entries->push_back({
				.id = u"ayu/backends"_q,
				.title = u"Backends"_q,
				.section = sctx.sectionId,
			});
		});
	});
});

} // namespace

rpl::producer<QString> AyuBackends::title() {
	return kMeta.title();
}

AyuBackends::AyuBackends(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void AyuBackends::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type AyuBackendsId() {
	return AyuBackends::Id();
}

} // namespace Settings
