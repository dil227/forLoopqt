#include <QApplication>
#include <QAbstractItemView>
#include <QFont>
#include <QGroupBox>
#include <QHash>
#include <QLabel>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMainWindow>
#include <QPair>
#include <QPushButton>
#include <QScrollArea>
#include <QTabWidget>
#include <QTextBrowser>
#include <QVBoxLayout>
#include <QWidget>
#include <QStringList>
#include <QVector>

// A Qt Widgets version of the uploaded Streamlit app.
// QListWidget items have checkboxes, so the user can select several options.

static QListWidget *addMultiSelect(QVBoxLayout *layout,
                                   const QString &label,
                                   const QStringList &options)
{
    auto *group = new QGroupBox(label);
    auto *groupLayout = new QVBoxLayout(group);
    auto *list = new QListWidget(group);
    list->setSelectionMode(QAbstractItemView::NoSelection);
    list->setMinimumHeight(110);

    for (const QString &option : options) {
        auto *item = new QListWidgetItem(option, list);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
    }

    groupLayout->addWidget(list);
    layout->addWidget(group);
    return list;
}

static QStringList checkedOptions(const QListWidget *list)
{
    QStringList result;
    for (int i = 0; i < list->count(); ++i) {
        const auto *item = list->item(i);
        if (item->checkState() == Qt::Checked)
            result.append(item->text());
    }
    return result;
}

static QWidget *scrollablePage(QWidget *content)
{
    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(content);
    return scroll;
}

class MainWindow : public QMainWindow
{
public:
    MainWindow()
    {
        setWindowTitle("Observe the iterations of your thought process");
        resize(820, 760);

        auto *tabs = new QTabWidget(this);
        setCentralWidget(tabs);
        tabs->addTab(makeExperienceTab(), "Experience");
        tabs->addTab(makeThoughtsTab(), "Thoughts");
        tabs->addTab(makeEmotionsTab(), "Emotions");
        tabs->addTab(makeActivitiesTab(), "Activities");
    }

private:
    QListWidget *intensityList = nullptr;
    QListWidget *emotionList = nullptr;
    QListWidget *expectationList = nullptr;
    QListWidget *contextList = nullptr;
    QTextBrowser *experienceOutput = nullptr;
    QVector<QListWidget *> activityLists;
    QLabel *scoreLabel = nullptr;
    QLabel *scoreMessage = nullptr;

    QWidget *makeExperienceTab()
    {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);

        const QStringList intensity = {
            "Non-Stimulating: I don't wanna do anything",
            "Activating: I wanna do something",
            "Very Intense: I wanna do EVERYTHING",
            "Overwhelming: self.overload()"
        };
        const QStringList emotionalValence = {
            "Sad: I can survive",
            "Happy: I want more of this",
            "Great: I don't want anything else",
            "Awful: self.escape()",
            "Peaceful: absence_of_boredom"
        };
        const QStringList expectations = {
            "if intentions = Connection: Make a meaningful connection",
            "elif expectations = Life's beauty lies in its impermanence",
            "elif Time_Pass: Tomorrow it will be a bad dream?",
            "elif Reframe: Try looking from a different perspective",
            "else Escape: Get out of here"
        };
        const QStringList contexts = {
            "awful: I was feeling bad",
            "delusion?",
            "elif illusion",
            "elif Chaos: external_chaos mirrors internal_chaos",
            "elif Determined: I had a plan",
            "elif silly",
            "elif Hurry: reasoning = Human tug of war",
            "elif Imperfect: I never said I was an angel",
            "else unknown"
        };

        intensityList = addMultiSelect(layout, "What is the intensity (ψ)?", intensity);
        emotionList = addMultiSelect(layout, "How would you characterize this feeling (θ)?", emotionalValence);
        expectationList = addMultiSelect(layout, "What follows this experience (σ)?", expectations);
        contextList = addMultiSelect(layout, "What was going on in your mind prior to this (α)?", contexts);

        auto *submit = new QPushButton("Submit");
        layout->addWidget(submit);
        experienceOutput = new QTextBrowser;
        experienceOutput->setMinimumHeight(150);
        layout->addWidget(experienceOutput);

        connect(submit, &QPushButton::clicked, this, [this]() {
            showExperienceRecommendations();
        });
        return scrollablePage(page);
    }

    void showExperienceRecommendations()
    {
        const QHash<QString, QString> intensityRecs = {
            {"Non-Stimulating: I don't wanna do anything", "Rest is valid."},
            {"Activating: I wanna do something", "Refer to activities section."},
            {"Very Intense: I wanna do EVERYTHING", "Pick one thing. Intensity without focus burns out fast."},
            {"Overwhelming: self.overload()", "Step away, breathe deeply. Overwhelm passes - don't make decisions now."}
        };
        const QHash<QString, QString> emotionRecs = {
            {"Sad: I can survive", "Reach out to someone you trust, or offer a prayer (Salah/Dua)."},
            {"Happy: I want more of this", "Reflect on what brought this joy - repeat and build on it."},
            {"Great: I don't want anything else", "Express gratitude. This state is a gift - be present in it."},
            {"Awful: self.escape()", "Breathe. This too shall pass. Seek shelter in Salah."},
            {"Peaceful: absence_of_boredom", "Sustain this with meaningful work or quiet rest."}
        };
        const QHash<QString, QString> expectationRecs = {
            {"if intentions = Connection: Make a meaningful connection", "Seek genuine connection - call someone, reach out."},
            {"elif expectations = Life's beauty lies in its impermanence", "Let go of what you're grasping. Beauty is in the moment."},
            {"elif Time_Pass: Tomorrow it will be a bad dream?", "You are right - tomorrow this will feel smaller. Hold on."},
            {"elif Reframe: Try looking from a different perspective", "Ask: what is this situation teaching me?"},
            {"else Escape: Get out of here", "If you need space, take it!"}
        };
        const QHash<QString, QString> contextRecs = {
            {"awful: I was feeling bad", "Acknowledge the feeling without judgment. It doesn't define you."},
            {"delusion?", "Ground yourself in facts. What do you know for certain?"},
            {"elif illusion", "Separate what is real from what you fear might be real."},
            {"elif Chaos: external_chaos mirrors internal_chaos", "It is only after chaos that a star is born."},
            {"elif Determined: I had a plan", "Plans require patience."},
            {"elif silly", "Laughter and lightness are valid responses. Don't overthink it."},
            {"elif Hurry: reasoning = Human tug of war", "Slow down. Most urgency is self-imposed."},
            {"elif Imperfect: I never said I was an angel", "Imperfection is human. Seek forgiveness and move forward."},
            {"else unknown", "Sit with the uncertainty. How can you be patient with something you don't know?"}
        };

        QString html;
        auto appendMatches = [&html](const QString &heading,
                                    const QStringList &selected,
                                    const QHash<QString, QString> &recommendations) {
            QStringList matches;
            for (const QString &choice : selected) {
                if (recommendations.contains(choice))
                    matches.append(recommendations.value(choice));
            }
            if (!matches.isEmpty()) {
                html += "<h3>" + heading.toHtmlEscaped() + "</h3><ul>";
                for (const QString &match : matches)
                    html += "<li>" + match.toHtmlEscaped() + "</li>";
                html += "</ul>";
            }
        };

        appendMatches("Intensity (ψ)", checkedOptions(intensityList), intensityRecs);
        appendMatches("Feeling (θ)", checkedOptions(emotionList), emotionRecs);
        appendMatches("What follows (σ)", checkedOptions(expectationList), expectationRecs);
        appendMatches("Prior context (α)", checkedOptions(contextList), contextRecs);

        if (html.isEmpty())
            experienceOutput->setText("Select some options above to get recommendations.");
        else
            experienceOutput->setHtml("<h2>Recommendations</h2>" + html);
    }

    QWidget *makeThoughtsTab()
    {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        addMultiSelect(layout, "Which areas matter to you?", {
            "Career", "Family and relationships", "Safety and security",
            "Personal growth", "Leisure and creativity", "Faith and spirituality",
            "Service to others", "Health and well-being"
        });
        addMultiSelect(layout, "What kind of focus fits this thought?", {
            "Something I can act on now",
            "Something I can prepare for",
            "Something I need to understand better",
            "Something outside my control",
            "Something I may need to release"
        });
        return scrollablePage(page);
    }

    QWidget *makeEmotionsTab()
    {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        auto *heading = new QLabel("Emotional Evaluation");
        QFont font = heading->font();
        font.setPointSize(font.pointSize() + 3);
        font.setBold(true);
        heading->setFont(font);
        layout->addWidget(heading);

        addMultiSelect(layout, "What do you feel?", {
            "Happy", "Sad", "Great", "Awful", "Frustrated",
            "Motivated", "Drained", "Free", "Peace"
        });
        addMultiSelect(layout, "What happened?", {
            "Something did not go as expected", "Something unfair",
            "Something unpleasant", "I don't know", "Something as expected"
        });
        addMultiSelect(layout, "What are your motives?", {
            "Gain something", "Change outcomes", "Change myself",
            "Continue current trajectory", "Pleasure principle", "Serotonin"
        });
        addMultiSelect(layout, "What is the reasoning process?", {
            "Black-and-white thinking", "It should go my way", "Is this a pattern?",
            "Catastrophizing", "Discounting the positive", "Emotional reasoning",
            "Fortune telling", "Predicting someone else's nice behaviour",
            "Entitlement", "False sense of helplessness - A paradox",
            "False sense of responsibility"
        });
        return scrollablePage(page);
    }

    QWidget *makeActivitiesTab()
    {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        layout->addWidget(new QLabel(
            "Check what you did today and compare productivity with the emotions you recorded."));

        const QVector<QPair<QString, QStringList>> groups = {
            {"if wanting to work on Passion = {career, academics, self-realization}",
             {"Studying", "Reading medicine", "x"}},
            {"if choosing Leisure {dopamine seeking, serotonin giving}",
             {"Hot tub !", "Swimming", "Game", "TV #", "Read $", "Coding %",
              "Write", "Drive", "Park", "Piano", "Weights", "x"}},
            {"{Faith, Spiritual}",
             {"Praying", "Reading Quran", "Supplication", "Dhikr",
              "Listening to a podcast", "Listening to Quran", "Generosity",
              "Tawakkul", "Reading Bible", "x"}},
            {"{Health, Self-care}",
             {"Clean", "Cook", "Protein", "Skin care", "Exercise", "x"}},
            {"{Connection, Interaction}", {"Family", "Friends", "Colleagues", "x"}}
        };

        for (const auto &group : groups) {
            QListWidget *list = addMultiSelect(layout, group.first, group.second);
            activityLists.append(list);
            connect(list, &QListWidget::itemChanged, this, [this]() { updateActivityScore(); });
        }

        auto *scoreBox = new QGroupBox("Daily productivity score");
        auto *scoreLayout = new QVBoxLayout(scoreBox);
        scoreLabel = new QLabel("0");
        QFont scoreFont = scoreLabel->font();
        scoreFont.setPointSize(scoreFont.pointSize() + 14);
        scoreFont.setBold(true);
        scoreLabel->setFont(scoreFont);
        scoreMessage = new QLabel;
        scoreMessage->setWordWrap(true);
        scoreLayout->addWidget(scoreLabel);
        scoreLayout->addWidget(new QLabel("0 activities completed × 10 points"));
        scoreLayout->addWidget(scoreMessage);
        layout->addWidget(scoreBox);
        updateActivityScore();
        return scrollablePage(page);
    }

    void updateActivityScore()
    {
        int completedTasks = 0;
        for (const QListWidget *list : activityLists)
            completedTasks += checkedOptions(list).size();

        const int score = completedTasks * 10;
        scoreLabel->setText(QString::number(score));
        // Update the activity-count line under the score.
        auto *scoreBox = qobject_cast<QGroupBox *>(scoreLabel->parentWidget());
        if (scoreBox) {
            auto *layout = qobject_cast<QVBoxLayout *>(scoreBox->layout());
            if (layout && layout->count() > 1) {
                auto *countLabel = qobject_cast<QLabel *>(layout->itemAt(1)->widget());
                if (countLabel) {
                    countLabel->setText(QString("%1 activities completed × 10 points")
                                        .arg(completedTasks));
                }
            }
        }

        QString message;
        if (score <= 100) {
            message = "(Quran 18:24) Do not say 'I will definitely do this tomorrow' without 'if Allah wills.'\n\n"
                      "(Quran 18:46) Wealth and children are adornments; everlasting good deeds are better in reward and hope.";
        } else if (score <= 200) {
            message = "(Quran 18:54) Humankind is the most argumentative of beings.";
        } else if (score <= 300) {
            message = "(Quran 17:67) In hardship people call on Allah, then turn away after rescue.";
        } else if (score <= 400) {
            message = "(Quran 15:97-99) Allah knows the heart is distressed; glorify, pray, and worship.";
        } else if (score <= 500) {
            message = "(Quran 15:88) Do not crave others' fleeting pleasures; be gracious.";
        } else if (score <= 600) {
            message = "(Quran 13:22) The patient seek their Lord's pleasure and respond to evil with good.";
        } else {
            message = "Your actions reflect sustained engagement.";
        }
        scoreMessage->setText(message);
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}
