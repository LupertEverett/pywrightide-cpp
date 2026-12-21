#include "widgets/FileEditWidget.hpp"
#include "data/IDESettings.hpp"

#include <QBoxLayout>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>
#include <QTimer>
#include <QKeyEvent>

#include <cstdint>

constexpr int NUMSTYLES = 11; // Number of styles WrightScript Lexer has

FileEditWidget::FileEditWidget(const fs::path& pyWrightDir, const fs::path& filePath, QWidget* parent)
    : IDETabWidget(TabKind::FileEditing, parent),
      m_scintilla(new ScintillaEdit()),
      // m_lexer(new WrightScriptLexer()),
      m_pyWrightDir(pyWrightDir),
      m_filePath(filePath),
      m_fileFolder(filePath.parent_path()),
      m_fileName("New File"),
      m_caretPosition(std::make_pair(0, 0)),
      m_oldCursorPos(-1),
      m_isFileModified(false),
      m_isANewFile(filePath.empty())
{

    auto settings = IDESettings::getSettings();
    auto fontName = settings.getFontName();
    auto fontSize = settings.getFontSize();
    bool boldFont = settings.getFontBoldness();

    //createFontInfos(fontName, fontSize, boldFont);
    setFontProperties(fontName, fontSize, boldFont);

    if (!m_isANewFile)
    {
        m_fileName = QString{m_filePath.filename().c_str()};
        loadFileContents(m_filePath);
    }

    m_scintilla->send(SCI_EMPTYUNDOBUFFER);
    m_scintilla->setChangeHistory(SC_CHANGE_HISTORY_ENABLED | SC_CHANGE_HISTORY_MARKERS);

    setupMargins();

    // if (m_lexer)
    //  m_scintilla->send(SCI_SETILEXER, 0, sptr_t(m_lexer));

    connectSignalsAndSlots();
    prepareMainLayout();
}

FileEditWidget::~FileEditWidget()
{
    // delete m_lexer;
    // m_lexer = nullptr;
}

void FileEditWidget::connectSignalsAndSlots()
{
    // TODO: Implement
    connect(m_scintilla, &ScintillaEdit::updateUi,
        this, &FileEditWidget::handleUpdateUI);
    connect(m_scintilla, &ScintillaEdit::savePointChanged,
        this, &FileEditWidget::handleSavePointChanged);
    connect(m_scintilla, &ScintillaEdit::modified,
        this, &FileEditWidget::handleModified);
}

void FileEditWidget::prepareMainLayout()
{
    auto mainLayout = new QVBoxLayout();

    mainLayout->addWidget(m_scintilla);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    setLayout(mainLayout);
}

void FileEditWidget::createFontInfos(const QString& fontName, int fontSize, bool boldFont)
{
    m_font = std::make_unique<QFont>(fontName, fontSize);
    m_font->setBold(boldFont);

    m_fontMetrics = std::make_unique<QFontMetrics>(*m_font);
}

void FileEditWidget::setupMargins()
{
    m_scintilla->setMargins(3);
    m_scintilla->setMarginTypeN(0, SC_MARGIN_NUMBER);
    m_scintilla->setMarginTypeN(1, SC_MARGIN_SYMBOL);
    m_scintilla->setMarginMaskN(1, SC_MASK_HISTORY);
    adjustLineMarginSize();
    m_scintilla->setMarginWidthN(1, 20);
    m_scintilla->setMarginWidthN(2, 1);
}

void FileEditWidget::adjustLineMarginSize()
{
    auto lineCount = m_scintilla->lineCount();

    std::string marginText = std::string{"0"} + std::to_string(lineCount);

    auto textWidth = m_scintilla->sends(SCI_TEXTWIDTH, STYLE_LINENUMBER, marginText.c_str());
    m_scintilla->setMarginWidthN(0, textWidth);
}

void FileEditWidget::adjustHorizontalScrollWidth()
{
    int lineLength = 0;
    int wordLength = 0;

    for (auto line = 0 ; line < m_scintilla->lineCount() ; line++)
    {
        if (lineLength < m_scintilla->lineLength(line))
        {
            lineLength = m_scintilla->lineLength(line);
            auto lineText = m_scintilla->getLine(line);
            wordLength = m_fontMetrics->boundingRect(QString::fromUtf8(lineText)).width();
        }
    }

    m_scintilla->setScrollWidth(wordLength - getTotalMarginLength());
}

Scintilla::sptr_t FileEditWidget::getTotalMarginLength() const
{
    sptr_t result = 0;

    for (sptr_t i = 0 ; i < m_scintilla->margins() ; i++)
        result += m_scintilla->marginWidthN(i);

    return result;
}

void FileEditWidget::supplyBuiltinMacrosToLexer(const QStringList& macros)
{
    // TODO: Implement
}

void FileEditWidget::supplyGameMacrosToLexer(const QStringList& macros)
{
    // TODO: Implement
}

void FileEditWidget::supplyCaseMacrosToLexer(const QStringList &macros)
{
    // TODO: Implement
}

void FileEditWidget::setFontProperties(const QString& fontName, int fontSize, bool boldFont)
{
    createFontInfos(fontName, fontSize, boldFont);

    for (int i = 0 ; i < NUMSTYLES ; i++)
    {
        m_scintilla->styleSetFont(i, fontName.toStdString().c_str());
        m_scintilla->styleSetSize(i, fontSize);
        m_scintilla->styleSetBold(i, boldFont);
    }
}

void FileEditWidget::supplyEditorColorThemeToLexer()
{
    // TODO: Implement
}

std::pair<Scintilla::sptr_t, Scintilla::sptr_t> FileEditWidget::getCursorPosition() const
{
    return m_caretPosition;
}

void FileEditWidget::SaveToFile()
{
    // TODO: Implement
    if (m_isANewFile)
    {
        auto newFileName = QFileDialog::getSaveFileName(this);

        if (newFileName.isEmpty())
            return;

        m_isANewFile = false;
        m_fileName = newFileName;
    }

    QFile outFile(m_filePath);

    if (outFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&outFile);
                
        auto bytes = m_scintilla->getText(m_scintilla->textLength());

        out << QString::fromUtf8(bytes);

        m_scintilla->setSavePoint();
        m_isFileModified = false;

        outFile.close();
    }
}

void FileEditWidget::insertAtCursorPosition(const QString& text)
{
    m_scintilla->insertText(m_scintilla->currentPos(), text.toStdString().c_str());
}

bool FileEditWidget::isFileModified() const
{
    return m_isFileModified;
}

void FileEditWidget::setWordWrap(bool enable)
{
    m_scintilla->setWrapMode(enable ? SC_WRAP_WORD : SC_WRAP_NONE);
}

void FileEditWidget::setHighlightStyle(bool fill)
{
    // TODO: Implement
}

fs::path FileEditWidget::getFilePath()
{
    return m_filePath;
}

QString FileEditWidget::getFileName()
{
    return m_fileName;
}

size_t FileEditWidget::getSelectionLength()
{
    // TODO: Implement
    
    return 0;
}

bool FileEditWidget::canUndo()
{
    return m_scintilla->get_doc()->can_undo();
}

bool FileEditWidget::canRedo()
{
    return m_scintilla->get_doc()->can_redo();
}

void FileEditWidget::doUndo()
{
    m_scintilla->undo();
}

void FileEditWidget::doRedo()
{
    m_scintilla->redo();
}

void FileEditWidget::keyPressEvent(QKeyEvent* event)
{
    if (event->keyCombination() == QKeyCombination(Qt::ControlModifier, Qt::Key_Z))
        doUndo();
    else if (event->keyCombination() == QKeyCombination(Qt::ControlModifier, Qt::Key_Y))
        doRedo();
    
    QWidget::keyPressEvent(event);
}

void FileEditWidget::loadFileContents(const fs::path& selectedFile)
{
    QFile readFile(selectedFile);

    if (readFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&readFile);

        m_scintilla->setText(in.readAll().toStdString().c_str());

        readFile.close();

        auto settings = IDESettings::getSettings();

        bool wordWrap = settings.getEditorEnableWordWrap();

        setWordWrap(wordWrap);

        if (!wordWrap)
            adjustHorizontalScrollWidth();
    }
}

void FileEditWidget::emitFileModified()
{
    emit fileModifiedChanged(false);
}

void FileEditWidget::handleSavePointChanged(bool dirty)
{
    m_isFileModified = dirty;

    // Do not emit this signal immediately, otherwise you'll get a crash
    QTimer::singleShot(50, [this, dirty]() { emit fileModifiedChanged(dirty); });
}

void FileEditWidget::handleUpdateUI(Scintilla::Update update)
{
    auto newcursorPos = m_scintilla->currentPos();

    if (newcursorPos != m_oldCursorPos)
    {
        m_oldCursorPos = newcursorPos;

        auto line = m_scintilla->lineFromPosition(newcursorPos);
        auto column = m_scintilla->column(newcursorPos);

        m_caretPosition.first = line;
        m_caretPosition.second = column;

        emit cursorPositionChanged(line, column);
    }
}

/*
void FileEditWidget::handleCursorPositionChanged()
{
    // TODO: Implement
    auto line = m_scintilla->lineFromPosition(m_scintilla->currentPos());
    auto column = m_scintilla->column(m_scintilla->currentPos());

    m_caretPosition = {line, column};
}
*/

void FileEditWidget::handleModified(Scintilla::ModificationFlags type, Scintilla::Position position, Scintilla::Position length, Scintilla::Position linesAdded,
		      const QByteArray& text, Scintilla::Position line, Scintilla::FoldLevel foldNow, Scintilla::FoldLevel foldPrev)
{
    if (static_cast<uint32_t>(type) & (static_cast<uint32_t>(Scintilla::ModificationFlags::InsertText) | static_cast<uint32_t>(Scintilla::ModificationFlags::DeleteText)))
        handleTextChanged();
}

void FileEditWidget::handleSelectionChanged()
{
    // TODO: Implement
}

void FileEditWidget::handleTextChanged()
{
    // TODO: Implement
    adjustLineMarginSize();

    // Apply code folding stuff

    // Readjust the horizontal scrollbar if word wrap is disabled
    if (!IDESettings::getSettings().getEditorEnableWordWrap())
        adjustHorizontalScrollWidth();

}
