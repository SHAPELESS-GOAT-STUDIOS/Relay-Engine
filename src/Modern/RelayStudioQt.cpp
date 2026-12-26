#include <QtWidgets>
#include <QProcess>
#include <QFileInfo>
#include <QDir>
#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QRadialGradient>
#include <QtMath>

struct ToolInfo
{
    QString id;
    QString exe;
    QString title;
    QString description;
};

static QVector<ToolInfo> toolCatalog()
{
    return {
        {"map", "RelayMapEditor.exe", "Map Editor", "Hammer-inspired 2D/3D map editing workspace."},
        {"model", "RelayModelViewer.exe", "Model Viewer", "Inspect models, skeletons, animation clips, and collision data."},
        {"material", "RelayMaterialEditor.exe", "Material Editor", "Inspect material properties and shader configuration."},
        {"texture", "RelayTextureTools.exe", "Texture Tools", "Preview texture assets, dimensions, formats, and mip levels."},
        {"sound", "RelaySoundEditor.exe", "Sound Editor", "Preview audio assets, sound events, and soundscapes."},
        {"ui", "RelayUIDesigner.exe", "UI Designer", "Arrange menus, HUD elements, panels, and responsive layouts."},
        {"compiler", "RelayCompiler.exe", "Compiler", "Review map, asset, and project build tasks."},
        {"sdk", "RelaySDKManager.exe", "SDK Manager", "Manage Relay SDK versions, modules, and development components."},
        {"migration", "RelaySourceMigration.exe", "Source Migration", "Analyze Source projects and review migration compatibility."},
        {"decompiler", "RelayDecompiler.exe", "Relay Decompiler", "Inspect project data when the developer's Allow Decomp permission permits it."},
        {"modules", "RelayModuleManager.exe", "Module Manager", "Review engine modules, versions, and dependencies."},
        {"assets", "RelayAssetBrowser.exe", "Asset Browser", "Browse project assets and dependencies."},
        {"preview", "RelayGamePreview.exe", "Game Preview", "Preview the current game project."},
        {"project", "RelayProjectManager.exe", "Project Manager", "Create, open, and configure Relay projects."},
        {"profiler", "RelayProfiler.exe", "Profiler", "Inspect performance counters and frame budgets."},
        {"ai", "RelayAIDebugger.exe", "AI Debugger", "Inspect NPC state, tasks, perception, and decisions."},
        {"navigation", "RelayNavigationDebugger.exe", "Navigation Debugger", "Inspect navigation regions, paths, and dynamic obstacles."},
        {"animation", "RelayAnimationEditor.exe", "Animation Editor", "Preview animation states, skeletons, and transitions."},
        {"surface", "RelaySurfaceEditor.exe", "Surface Editor", "Configure surface properties and interaction responses."}
    };
}

static ToolInfo toolForId(const QString& id)
{
    for (const ToolInfo& info : toolCatalog())
        if (info.id.compare(id, Qt::CaseInsensitive) == 0)
            return info;
    return {"map", "RelayMapEditor.exe", "Map Editor", "Map editing workspace."};
}

static QString toolIdFromExecutable(const QString& executable)
{
    for (const ToolInfo& info : toolCatalog())
        if (QFileInfo(executable).fileName().compare(info.exe, Qt::CaseInsensitive) == 0)
            return info.id;
    return QString();
}

static QString appResourcePath(const QString& relative)
{
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString local = QDir(appDir).filePath(relative);
    if (QFileInfo::exists(local))
        return local;
    return QDir::cleanPath(QDir(appDir).filePath("../" + relative));
}

class PreviewCanvas : public QWidget
{
public:
    explicit PreviewCanvas(const QString& type, QWidget* parent = nullptr)
        : QWidget(parent), m_type(type)
    {
        setMinimumSize(360, 220);
        setAutoFillBackground(false);
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.fillRect(rect(), QColor(24, 29, 37));
        const QRect area = rect().adjusted(1, 1, -1, -1);

        if (m_type == "map" || m_type == "navigation")
        {
            painter.setPen(QPen(QColor(45, 55, 68), 1));
            const int step = 24;
            for (int x = 0; x < width(); x += step) painter.drawLine(x, 0, x, height());
            for (int y = 0; y < height(); y += step) painter.drawLine(0, y, width(), y);
            painter.setPen(QPen(QColor(55, 151, 225), 2));
            painter.drawLine(width() / 2, 0, width() / 2, height());
            painter.setPen(QPen(QColor(205, 85, 85), 2));
            painter.drawLine(0, height() / 2, width(), height() / 2);
            painter.setPen(QPen(QColor(92, 112, 133), 2));
            painter.setBrush(QColor(56, 69, 84));
            painter.drawRect(area.center().x() - 85, area.center().y() - 50, 170, 100);
            painter.setBrush(QColor(49, 87, 118));
            painter.drawRect(area.center().x() - 35, area.center().y() - 105, 70, 55);
            painter.setPen(QColor(190, 204, 219));
            painter.drawText(14, 24, "ORTHOGRAPHIC / WORLD VIEW - UI PREVIEW");
        }
        else if (m_type == "material" || m_type == "model" || m_type == "animation")
        {
            QRadialGradient gradient(QPointF(width() * 0.5, height() * 0.48), qMin(width(), height()) * 0.34);
            gradient.setColorAt(0.0, QColor(139, 181, 211));
            gradient.setColorAt(0.62, QColor(53, 86, 117));
            gradient.setColorAt(1.0, QColor(24, 35, 48));
            painter.setPen(QPen(QColor(115, 143, 166), 1));
            painter.setBrush(gradient);
            const int radius = qMin(width(), height()) / 4;
            painter.drawEllipse(area.center(), radius, radius);
            painter.setPen(QColor(197, 211, 224));
            painter.drawText(14, 24, m_type == "material" ? "MATERIAL PREVIEW" : "MODEL / ANIMATION PREVIEW");
        }
        else if (m_type == "sound")
        {
            painter.setPen(QPen(QColor(58, 77, 95), 1));
            for (int y = 40; y < height(); y += 40) painter.drawLine(0, y, width(), y);
            QPainterPath path;
            path.moveTo(0, height() / 2);
            for (int x = 0; x < width(); x += 4)
            {
                const qreal value = qSin(qreal(x) * 0.045) * (20 + 9 * qSin(qreal(x) * 0.013));
                path.lineTo(x, height() / 2 + value);
            }
            painter.setPen(QPen(QColor(85, 178, 147), 2));
            painter.drawPath(path);
            painter.setPen(QColor(197, 211, 224));
            painter.drawText(14, 24, "AUDIO WAVEFORM PREVIEW");
        }
        else if (m_type == "ui")
        {
            painter.setPen(QPen(QColor(83, 101, 119), 1));
            painter.setBrush(QColor(40, 49, 61));
            painter.drawRoundedRect(area.adjusted(40, 28, -40, -28), 8, 8);
            painter.setBrush(QColor(65, 85, 107));
            painter.drawRoundedRect(QRect(area.center().x() - 78, area.center().y() - 24, 156, 42), 6, 6);
            painter.setPen(QColor(225, 231, 238));
            painter.drawText(QRect(area.center().x() - 78, area.center().y() - 24, 156, 42), Qt::AlignCenter, "Example Button");
            painter.drawText(14, 24, "UI CANVAS PREVIEW");
        }
        else if (m_type == "texture")
        {
            const int tile = 18;
            for (int y = 0; y < height(); y += tile)
                for (int x = 0; x < width(); x += tile)
                    painter.fillRect(x, y, tile, tile, ((x / tile + y / tile) % 2) ? QColor(73, 82, 94) : QColor(43, 51, 62));
            painter.setPen(QColor(220, 229, 238));
            painter.drawText(14, 24, "TEXTURE / CHECKERBOARD PREVIEW");
        }
        else
        {
            painter.setPen(QPen(QColor(67, 87, 107), 1));
            painter.drawRoundedRect(area.adjusted(24, 24, -24, -24), 8, 8);
            painter.setPen(QColor(186, 201, 216));
            painter.drawText(area, Qt::AlignCenter, "RELAY UI PREVIEW\n\nNo engine runtime is connected yet.");
        }
    }

private:
    QString m_type;
};

class ToolPage : public QWidget
{
public:
    explicit ToolPage(const QString& toolId, bool standalone, QWidget* parent = nullptr)
        : QWidget(parent), m_tool(toolForId(toolId))
    {
        QVBoxLayout* root = new QVBoxLayout(this);
        root->setContentsMargins(14, 14, 14, 14);
        root->setSpacing(10);

        QHBoxLayout* heading = new QHBoxLayout();
        QVBoxLayout* headingText = new QVBoxLayout();
        QLabel* title = new QLabel(m_tool.title);
        title->setObjectName("pageTitle");
        QLabel* subtitle = new QLabel(m_tool.description);
        subtitle->setObjectName("mutedText");
        subtitle->setWordWrap(true);
        headingText->addWidget(title);
        headingText->addWidget(subtitle);
        heading->addLayout(headingText, 1);

        if (standalone)
        {
            QPushButton* dockButton = new QPushButton("Open in Relay Studio");
            dockButton->setObjectName("accentButton");
            connect(dockButton, &QPushButton::clicked, this, [this]() {
                QString studio = QDir(QCoreApplication::applicationDirPath()).filePath("../RelayStudio.exe");
                studio = QDir::cleanPath(studio);
                if (!QFileInfo::exists(studio))
                    studio = QDir(QCoreApplication::applicationDirPath()).filePath("RelayStudio.exe");
                QProcess::startDetached(studio, {"--open-tool", m_tool.id});
            });
            heading->addWidget(dockButton);
        }
        root->addLayout(heading);

        if (m_tool.id == "decompiler")
        {
            QFrame* notice = new QFrame();
            notice->setObjectName("warningPanel");
            QVBoxLayout* noticeLayout = new QVBoxLayout(notice);
            QLabel* noticeTitle = new QLabel("Project protection is enabled");
            noticeTitle->setObjectName("sectionTitle");
            QLabel* noticeText = new QLabel("This is a UI demonstration. The official Relay Decompiler is intended to respect the project's Allow Decomp permission. No decompilation functions are implemented here.");
            noticeText->setWordWrap(true);
            noticeLayout->addWidget(noticeTitle);
            noticeLayout->addWidget(noticeText);
            root->addWidget(notice);
        }

        QHBoxLayout* actions = new QHBoxLayout();
        addPreviewAction(actions, "New", "A new item would be created by a future implementation.");
        addPreviewAction(actions, "Import", "An import workflow would be opened by a future implementation.");
        addPreviewAction(actions, "Validate", "Validation is not implemented in this UI preview.");
        actions->addStretch(1);
        root->addLayout(actions);
        root->addWidget(buildContent(), 1);

        QLabel* footer = new QLabel("UI PREVIEW  •  Demo controls only  •  Engine functionality is not connected");
        footer->setObjectName("mutedText");
        root->addWidget(footer);
    }

private:
    void addPreviewAction(QHBoxLayout* layout, const QString& text, const QString& message)
    {
        QPushButton* button = new QPushButton(text);
        layout->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this, message]() {
            QMessageBox::information(this, "Relay UI Preview", message);
        });
    }

    QWidget* buildContent()
    {
        if (m_tool.id == "map" || m_tool.id == "model" || m_tool.id == "material" ||
            m_tool.id == "texture" || m_tool.id == "sound" || m_tool.id == "ui" ||
            m_tool.id == "animation" || m_tool.id == "navigation")
        {
            QSplitter* splitter = new QSplitter(Qt::Horizontal);
            PreviewCanvas* canvas = new PreviewCanvas(m_tool.id);
            QWidget* side = new QWidget();
            QVBoxLayout* sideLayout = new QVBoxLayout(side);
            QLabel* inspectorTitle = new QLabel(m_tool.id == "map" ? "World Explorer" : "Properties");
            inspectorTitle->setObjectName("sectionTitle");
            sideLayout->addWidget(inspectorTitle);
            QTreeWidget* tree = new QTreeWidget();
            tree->setHeaderLabels({"Item", "Value"});
            tree->addTopLevelItem(new QTreeWidgetItem({"Demo Object", "Default"}));
            tree->addTopLevelItem(new QTreeWidgetItem({"Transform", "0, 0, 0"}));
            tree->addTopLevelItem(new QTreeWidgetItem({"Material", "Relay/Default"}));
            tree->addTopLevelItem(new QTreeWidgetItem({"Status", "Preview"}));
            sideLayout->addWidget(tree, 1);
            splitter->addWidget(canvas);
            splitter->addWidget(side);
            splitter->setStretchFactor(0, 3);
            splitter->setStretchFactor(1, 1);
            return splitter;
        }

        QWidget* page = new QWidget();
        QVBoxLayout* layout = new QVBoxLayout(page);
        if (m_tool.id == "compiler")
        {
            QLabel* note = new QLabel("Build queue (illustrative)");
            note->setObjectName("sectionTitle");
            QListWidget* list = new QListWidget();
            const QStringList rows = {"Check project settings", "Resolve asset references", "Compile map data", "Process materials", "Package runtime files"};
            for (const QString& row : rows)
                list->addItem(row + "  —  Not started");
            QPushButton* build = new QPushButton("Simulate Build");
            connect(build, &QPushButton::clicked, this, [list]() {
                for (int i = 0; i < list->count(); ++i)
                    list->item(i)->setText(list->item(i)->text().section(" — ", 0, 0) + "  —  Demo only");
            });
            layout->addWidget(note);
            layout->addWidget(list, 1);
            layout->addWidget(build);
        }
        else if (m_tool.id == "sdk" || m_tool.id == "modules")
        {
            QTableWidget* table = new QTableWidget(5, 3);
            table->setHorizontalHeaderLabels({"Component", "Version", "State"});
            const QStringList rows = {"Relay Base SDK", "C++ Headers", "C# API", "Map Tools", "Asset Tools"};
            for (int i = 0; i < rows.size(); ++i)
            {
                table->setItem(i, 0, new QTableWidgetItem(rows[i]));
                table->setItem(i, 1, new QTableWidgetItem("Planned"));
                table->setItem(i, 2, new QTableWidgetItem("Not installed"));
            }
            table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
            layout->addWidget(new QLabel(m_tool.id == "sdk" ? "SDK components" : "Engine modules"));
            layout->addWidget(table, 1);
            layout->addWidget(new QLabel("Package management is a visual mockup; no downloads or installation occur."));
        }
        else if (m_tool.id == "migration")
        {
            QTreeWidget* tree = new QTreeWidget();
            tree->setHeaderLabels({"Migration profile", "Support"});
            const QStringList profiles = {"Source SDK 2013", "Half-Life 2 family", "Portal 2", "Team Fortress 2", "Custom Source mod"};
            for (const QString& item : profiles)
                tree->addTopLevelItem(new QTreeWidgetItem({item, "Research planned"}));
            layout->addWidget(new QLabel("Source project compatibility profiles"));
            layout->addWidget(tree, 1);
            layout->addWidget(new QLabel("This preview does not read or convert game files."));
        }
        else if (m_tool.id == "profiler" || m_tool.id == "ai")
        {
            QTableWidget* table = new QTableWidget(5, 2);
            table->setHorizontalHeaderLabels({"Metric", "Demo value"});
            const QStringList labels = m_tool.id == "ai"
                ? QStringList{"Current NPC state", "Active task", "Navigation target", "Perception events", "Decision trace"}
                : QStringList{"Frame time", "CPU jobs", "GPU time", "Memory budget", "Active entities"};
            for (int i = 0; i < labels.size(); ++i)
            {
                table->setItem(i, 0, new QTableWidgetItem(labels[i]));
                table->setItem(i, 1, new QTableWidgetItem("Not connected"));
            }
            table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
            layout->addWidget(table);
            layout->addWidget(new QLabel("Live diagnostics will be available after the runtime is implemented."));
        }
        else if (m_tool.id == "project")
        {
            QFormLayout* form = new QFormLayout();
            QComboBox* projectType = new QComboBox();
            projectType->addItems({"3D Game", "2D Game", "Sandbox Template", "Empty Project"});
            QComboBox* renderer = new QComboBox();
            renderer->addItems({"Automatic (planned)", "Direct3D 9", "Direct3D 10", "Direct3D 11", "Direct3D 12", "Vulkan", "OpenGL", "Software", "Relay Renderer"});
            QComboBox* target = new QComboBox();
            target->addItems({"Windows", "Linux", "macOS", "Android", "iOS", "Console (SDK required)"});
            form->addRow("Project name", new QLineEdit("My Relay Game"));
            form->addRow("Project type", projectType);
            form->addRow("Renderer preference", renderer);
            form->addRow("Export target", target);
            layout->addLayout(form);
            layout->addWidget(new QLabel("Project creation and renderer selection are not connected in this UI preview."));
            layout->addStretch(1);
        }
        else if (m_tool.id == "preview")
        {
            layout->addWidget(new PreviewCanvas("game"), 1);
            QHBoxLayout* controls = new QHBoxLayout();
            controls->addWidget(new QPushButton("Play"));
            controls->addWidget(new QPushButton("Pause"));
            controls->addWidget(new QPushButton("Stop"));
            layout->addLayout(controls);
        }
        else if (m_tool.id == "assets")
        {
            QTreeWidget* tree = new QTreeWidget();
            tree->setHeaderLabels({"Asset", "Type"});
            const QStringList items = {"Maps", "Materials", "Models", "Sounds", "Textures", "UI"};
            for (const QString& item : items)
                tree->addTopLevelItem(new QTreeWidgetItem({item, "Folder"}));
            layout->addWidget(tree);
        }
        else
        {
            layout->addWidget(new QLabel("This tool's interface is a placeholder for the first Relay Studio UI pass."));
            layout->addWidget(new PreviewCanvas("generic"), 1);
        }
        return page;
    }

    ToolInfo m_tool;
};

class RelayStudioWindow : public QMainWindow
{
public:
    explicit RelayStudioWindow(QWidget* parent = nullptr)
        : QMainWindow(parent)
    {
        setWindowTitle("Relay Studio");
        resize(1440, 900);
        setMinimumSize(1024, 680);

        m_center = new QTabWidget();
        m_center->setDocumentMode(true);
        m_center->addTab(buildWelcomePage(), "Welcome");
        m_center->addTab(buildMapPage(), "Map Workspace");
        setCentralWidget(m_center);

        createUtilityDocks();
        createMenus();
        createToolbar();
        statusBar()->showMessage("Relay Studio UI Preview — Engine and tool functionality is not connected.");
    }

    void openToolDock(const QString& id)
    {
        if (!m_toolDocks.contains(id))
        {
            const ToolInfo info = toolForId(id);
            QDockWidget* dock = new QDockWidget(info.title, this);
            dock->setObjectName("ToolDock_" + id);
            dock->setAllowedAreas(Qt::AllDockWidgetAreas);
            dock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable | QDockWidget::DockWidgetClosable);
            dock->setWidget(new ToolPage(id, false));
            addDockWidget(Qt::RightDockWidgetArea, dock);
            if (m_inspectorDock) tabifyDockWidget(m_inspectorDock, dock);
            m_toolDocks.insert(id, dock);
            m_windowMenu->addAction(dock->toggleViewAction());
        }
        m_toolDocks[id]->show();
        m_toolDocks[id]->raise();
        statusBar()->showMessage(toolForId(id).title + " opened in Relay Studio.");
    }

private:
    QWidget* buildWelcomePage()
    {
        QWidget* page = new QWidget();
        QVBoxLayout* layout = new QVBoxLayout(page);
        layout->setContentsMargins(30, 28, 30, 28);
        QLabel* heading = new QLabel("Welcome to Relay Studio");
        heading->setObjectName("welcomeTitle");
        QLabel* intro = new QLabel("A modular game-development environment by SHAPELESS GOAT STUDIOS.");
        intro->setObjectName("mutedText");
        layout->addWidget(heading);
        layout->addWidget(intro);
        QFrame* card = new QFrame();
        card->setObjectName("welcomeCard");
        QVBoxLayout* cardLayout = new QVBoxLayout(card);
        QLabel* status = new QLabel("PRE-DEVELOPMENT UI PREVIEW");
        status->setObjectName("sectionTitle");
        QLabel* body = new QLabel("This is a visual shell only. Project loading, rendering, compilation, scripting, and SDK operations are not implemented yet.");
        body->setWordWrap(true);
        cardLayout->addWidget(status);
        cardLayout->addWidget(body);
        layout->addWidget(card);

        QLabel* toolsLabel = new QLabel("Open a development tool");
        toolsLabel->setObjectName("sectionTitle");
        layout->addWidget(toolsLabel);
        QGridLayout* grid = new QGridLayout();
        int col = 0;
        int row = 0;
        for (const ToolInfo& info : toolCatalog())
        {
            QPushButton* button = new QPushButton(info.title);
            button->setMinimumHeight(42);
            button->setToolTip(info.description);
            connect(button, &QPushButton::clicked, this, [this, id = info.id]() { openToolDock(id); });
            grid->addWidget(button, row, col);
            if (++col == 3) { col = 0; ++row; }
        }
        layout->addLayout(grid);
        layout->addStretch(1);
        return page;
    }

    QWidget* buildMapPage()
    {
        QWidget* page = new QWidget();
        QVBoxLayout* layout = new QVBoxLayout(page);
        QHBoxLayout* bar = new QHBoxLayout();
        const QStringList labels = {"Select", "Entity", "Brush", "Texture", "Measure", "Run Preview"};
        for (const QString& label : labels) bar->addWidget(new QPushButton(label));
        bar->addStretch(1);
        layout->addLayout(bar);
        layout->addWidget(new PreviewCanvas("map"), 1);
        return page;
    }

    QDockWidget* makeDock(const QString& title, const QString& objectName, QWidget* content, Qt::DockWidgetArea area)
    {
        QDockWidget* dock = new QDockWidget(title, this);
        dock->setObjectName(objectName);
        dock->setAllowedAreas(Qt::AllDockWidgetAreas);
        dock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable | QDockWidget::DockWidgetClosable);
        dock->setWidget(content);
        addDockWidget(area, dock);
        m_windowMenu->addAction(dock->toggleViewAction());
        return dock;
    }

    void createUtilityDocks()
    {
        m_windowMenu = menuBar()->addMenu("&Window");

        QTreeWidget* hierarchy = new QTreeWidget();
        hierarchy->setHeaderLabel("World Explorer");
        auto* world = new QTreeWidgetItem(hierarchy, {"World"});
        new QTreeWidgetItem(world, {"Camera"});
        new QTreeWidgetItem(world, {"Light"});
        new QTreeWidgetItem(world, {"Demo Entity"});
        hierarchy->expandAll();
        makeDock("World Explorer", "WorldExplorerDock", hierarchy, Qt::LeftDockWidgetArea);

        QListWidget* assets = new QListWidget();
        for (const QString& item : QStringList{"Maps", "Materials", "Models", "Sounds", "Textures", "UI", "Scripts"})
            assets->addItem(item);
        makeDock("Asset Browser", "AssetBrowserDock", assets, Qt::BottomDockWidgetArea);

        QWidget* inspector = new QWidget();
        QFormLayout* form = new QFormLayout(inspector);
        form->addRow("Name", new QLineEdit("Demo Entity"));
        QComboBox* entityClass = new QComboBox();
        entityClass->addItems({"prop_static", "prop_dynamic", "light", "logic_relay", "info_player_start"});
        form->addRow("Class", entityClass);
        form->addRow("Position", new QLineEdit("0, 0, 0"));
        form->addRow("Rotation", new QLineEdit("0, 0, 0"));
        form->addRow("Scale", new QLineEdit("1, 1, 1"));
        m_inspectorDock = makeDock("Inspector", "InspectorDock", inspector, Qt::RightDockWidgetArea);

        QPlainTextEdit* output = new QPlainTextEdit();
        output->setReadOnly(true);
        output->setPlainText("Relay Studio UI Preview\nNo engine runtime is connected.\nBuild and output systems will appear here in a future implementation.");
        makeDock("Output", "OutputDock", output, Qt::BottomDockWidgetArea);

        QWidget* console = new QWidget();
        QVBoxLayout* consoleLayout = new QVBoxLayout(console);
        QPlainTextEdit* consoleLog = new QPlainTextEdit();
        consoleLog->setReadOnly(true);
        consoleLog->setMaximumHeight(110);
        consoleLog->setPlainText("Relay Console — demonstration only");
        QLineEdit* command = new QLineEdit();
        command->setPlaceholderText("Enter a demonstration command...");
        consoleLayout->addWidget(consoleLog);
        consoleLayout->addWidget(command);
        connect(command, &QLineEdit::returnPressed, this, [command, consoleLog]() {
            consoleLog->appendPlainText("> " + command->text() + "\nCommand execution is not implemented.");
            command->clear();
        });
        makeDock("Console", "ConsoleDock", console, Qt::BottomDockWidgetArea);
    }

    void createMenus()
    {
        QMenu* file = menuBar()->addMenu("&File");
        file->addAction("New Project...", this, [this]() { statusBar()->showMessage("New Project — UI preview only."); });
        file->addAction("Open Project...", this, [this]() { statusBar()->showMessage("Open Project — UI preview only."); });
        file->addSeparator();
        file->addAction("Save", this, [this]() { statusBar()->showMessage("Save — UI preview only."); });
        file->addSeparator();
        file->addAction("Exit", this, &QWidget::close);

        QMenu* edit = menuBar()->addMenu("&Edit");
        edit->addAction("Undo");
        edit->addAction("Redo");
        edit->addSeparator();
        edit->addAction("Preferences...", this, [this]() { statusBar()->showMessage("Preferences — UI preview only."); });

        QMenu* view = menuBar()->addMenu("&View");
        view->addAction("Welcome", this, [this]() { m_center->setCurrentIndex(0); });
        view->addAction("Map Workspace", this, [this]() { m_center->setCurrentIndex(1); });

        QMenu* tools = menuBar()->addMenu("&Tools");
        for (const ToolInfo& info : toolCatalog())
            tools->addAction(info.title, this, [this, id = info.id]() { openToolDock(id); });
        tools->addSeparator();
        tools->addAction("Open SDK Manager as Standalone", this, []() {
            QString path = QDir(QCoreApplication::applicationDirPath()).filePath("Tools/RelaySDKManager.exe");
            QProcess::startDetached(path);
        });

        QMenu* project = menuBar()->addMenu("&Project");
        project->addAction("Project Settings...", this, [this]() { openToolDock("project"); });
        project->addAction("Export / Build Settings...", this, [this]() { openToolDock("compiler"); });

        QMenu* help = menuBar()->addMenu("&Help");
        help->addAction("About Relay Engine", this, [this]() {
            QMessageBox::about(this, "About Relay Studio", "Relay Studio\nSHAPELESS GOAT STUDIOS\n\nPre-development GUI demonstration. No engine functionality is connected.");
        });
    }

    void createToolbar()
    {
        QToolBar* toolbar = addToolBar("Main");
        toolbar->setMovable(true);
        toolbar->addAction("New", this, [this]() { statusBar()->showMessage("New project — preview only."); });
        toolbar->addAction("Open", this, [this]() { statusBar()->showMessage("Open project — preview only."); });
        toolbar->addSeparator();
        toolbar->addAction("Save", this, [this]() { statusBar()->showMessage("Save — preview only."); });
        toolbar->addSeparator();
        toolbar->addAction("Play", this, [this]() { statusBar()->showMessage("Game Preview is not connected."); });
        toolbar->addAction("Stop", this, [this]() { statusBar()->showMessage("No game session is running."); });
    }

    QTabWidget* m_center = nullptr;
    QMenu* m_windowMenu = nullptr;
    QDockWidget* m_inspectorDock = nullptr;
    QHash<QString, QDockWidget*> m_toolDocks;
};

class StandaloneToolWindow : public QMainWindow
{
public:
    explicit StandaloneToolWindow(const QString& toolId)
    {
        const ToolInfo info = toolForId(toolId);
        setWindowTitle("Relay " + info.title);
        resize(1180, 760);
        setMinimumSize(800, 560);
        setCentralWidget(new ToolPage(toolId, true));
        QMenu* file = menuBar()->addMenu("&File");
        file->addAction("Close", this, &QWidget::close);
        QMenu* window = menuBar()->addMenu("&Window");
        window->addAction("Open Main Relay Studio", this, []() {
            const QString appDir = QCoreApplication::applicationDirPath();
            QString studio = QDir::cleanPath(QDir(appDir).filePath("../RelayStudio.exe"));
            if (!QFileInfo::exists(studio)) studio = QDir(appDir).filePath("RelayStudio.exe");
            QProcess::startDetached(studio);
        });
        QMenu* help = menuBar()->addMenu("&Help");
        help->addAction("About", this, [this]() {
            QMessageBox::about(this, "Relay Tool", "Relay Engine tool UI preview.\nNo project data is modified.");
        });
        statusBar()->showMessage("Standalone tool preview — use 'Open in Relay Studio' to view the docked version.");
    }
};

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("Relay Studio");
    QApplication::setOrganizationName("SHAPELESS GOAT STUDIOS");
    QApplication::setStyle(QStyleFactory::create("Fusion"));

    QFile theme(appResourcePath("Resources/Themes/Relay-Dark.qss"));
    if (theme.open(QIODevice::ReadOnly | QIODevice::Text))
        app.setStyleSheet(QString::fromUtf8(theme.readAll()));

    QString requestedTool;
    const QStringList args = app.arguments();
    for (int i = 1; i < args.size(); ++i)
    {
        if (args[i] == "--open-tool" && i + 1 < args.size())
            requestedTool = args[++i];
        else if (args[i].startsWith("--open-tool="))
            requestedTool = args[i].section('=', 1);
    }

    const QString executable = QFileInfo(QCoreApplication::applicationFilePath()).fileName();
    const QString aliasTool = toolIdFromExecutable(executable);

    if (!requestedTool.isEmpty())
    {
        RelayStudioWindow window;
        window.openToolDock(requestedTool);
        window.show();
        return app.exec();
    }

    if (!aliasTool.isEmpty())
    {
        StandaloneToolWindow window(aliasTool);
        window.show();
        return app.exec();
    }

    RelayStudioWindow window;
    window.show();
    return app.exec();
}
