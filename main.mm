#import <Cocoa/Cocoa.h>
#include "core/Game.h"

static NSString *ns(const std::string& text) {
    return [NSString stringWithUTF8String:text.c_str()];
}

static std::string ss(NSString *text) {
    return text ? std::string([text UTF8String]) : "";
}

@interface AppDelegate : NSObject <NSApplicationDelegate>
@end

@implementation AppDelegate {
    NSWindow *window;
    NSView *view;
    Game game;

    NSPopUpButton *playerMenu;
    NSPopUpButton *scoreMenu;
    NSTextField *clueField;
    NSTextField *caseField;

    std::vector<int> runoffPlayers;
}

- (void)applicationDidFinishLaunching:(NSNotification *)notification {
    window = [[NSWindow alloc] initWithContentRect:NSMakeRect(100, 100, 900, 620)
                                         styleMask:NSWindowStyleMaskTitled |
                                                   NSWindowStyleMaskClosable |
                                                   NSWindowStyleMaskResizable
                                           backing:NSBackingStoreBuffered
                                             defer:NO];

    [window setTitle:@"The Chameleon"];
    [window makeKeyAndOrderFront:nil];

    view = [window contentView];

    [self setupScreen];
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender {
    return YES;
}

- (void)clear {
    for (NSView *subview in [[view subviews] copy]) {
        [subview removeFromSuperview];
    }
}

- (NSTextField *)label:(NSString *)text x:(int)x y:(int)y w:(int)w h:(int)h size:(int)size bold:(BOOL)bold {
    NSTextField *label = [[NSTextField alloc] initWithFrame:NSMakeRect(x, y, w, h)];
    [label setStringValue:text];
    [label setEditable:NO];
    [label setBordered:NO];
    [label setDrawsBackground:NO];
    [label setFont:bold ? [NSFont boldSystemFontOfSize:size] : [NSFont systemFontOfSize:size]];
    [view addSubview:label];
    return label;
}

- (NSButton *)button:(NSString *)text x:(int)x y:(int)y w:(int)w h:(int)h action:(SEL)action tag:(int)tag {
    NSButton *button = [NSButton buttonWithTitle:text target:self action:action];
    [button setFrame:NSMakeRect(x, y, w, h)];
    [button setTag:tag];
    [view addSubview:button];
    return button;
}

- (void)header {
    [self label:@"The Chameleon" x:30 y:560 w:360 h:40 size:30 bold:YES];

    NSString *score = [NSString stringWithFormat:@"Round %d     Group %d     Chameleon %d",
                       game.getRoundNumber(),
                       game.getGroupScore(),
                       game.getChameleonScore()];

    [self label:score x:510 y:568 w:350 h:25 size:16 bold:YES];
}

- (void)setupScreen {
    [self clear];
    [self header];

    [self label:@"Start Game" x:40 y:480 w:300 h:35 size:26 bold:YES];

    [self label:@"Players" x:40 y:430 w:120 h:25 size:16 bold:YES];
    playerMenu = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(40, 395, 180, 32)];

    for (int i = 3; i <= 8; i++) {
        [playerMenu addItemWithTitle:[NSString stringWithFormat:@"%d players", i]];
    }

    [playerMenu selectItemAtIndex:2];
    [view addSubview:playerMenu];

    [self label:@"Points To Win" x:260 y:430 w:160 h:25 size:16 bold:YES];
    scoreMenu = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(260, 395, 180, 32)];

    [scoreMenu addItemWithTitle:@"3 points"];
    [scoreMenu addItemWithTitle:@"5 points"];
    [scoreMenu addItemWithTitle:@"7 points"];
    [scoreMenu selectItemAtIndex:1];

    [view addSubview:scoreMenu];

    [self button:@"Start Game" x:40 y:330 w:150 h:40 action:@selector(startGame) tag:0];

    [self label:@"Rules:" x:40 y:260 w:500 h:25 size:18 bold:YES];
    [self label:@"1. Everyone gets the category. Only non-Chameleons get the secret word." x:40 y:225 w:760 h:25 size:15 bold:NO];
    [self label:@"2. Everyone gives one clue, then makes a case before voting." x:40 y:195 w:760 h:25 size:15 bold:NO];
    [self label:@"3. Ties go to a runoff vote. A second tie lets the Chameleon escape." x:40 y:165 w:760 h:25 size:15 bold:NO];
}

- (void)startGame {
    int playerCount = (int)[playerMenu indexOfSelectedItem] + 3;
    int scores[] = {3, 5, 7};

    game.setupPlayers(playerCount);
    game.setTargetScore(scores[[scoreMenu indexOfSelectedItem]]);

    [self nextRound];
}

- (void)nextRound {
    game.startRound();
    [self revealScreen];
}

- (void)revealScreen {
    [self clear];
    [self header];

    [self label:@"Your Secret Info" x:40 y:485 w:400 h:35 size:26 bold:YES];
    [self label:ns("Category: " + game.getCurrentCategory()) x:40 y:440 w:400 h:25 size:18 bold:YES];

    if (game.getPlayers()[0].isChameleon) {
        [self label:@"You are the CHAMELEON" x:40 y:350 w:780 h:55 size:40 bold:YES];
        [self label:@"You do not know the secret word. Blend in and survive the vote." x:40 y:315 w:780 h:25 size:16 bold:NO];
    } else {
        [self label:ns("Secret word: " + game.getSecretWord()) x:40 y:350 w:780 h:55 size:40 bold:YES];
        [self label:@"Give a clue that proves you know the word without making it too obvious." x:40 y:315 w:780 h:25 size:16 bold:NO];
    }

    [self button:@"Continue" x:40 y:250 w:140 h:40 action:@selector(clueScreen) tag:0];
}

- (void)clueScreen {
    [self clear];
    [self header];

    [self label:@"Clue Phase" x:40 y:490 w:400 h:35 size:26 bold:YES];
    [self label:@"Enter one clue." x:40 y:455 w:400 h:25 size:16 bold:NO];

    clueField = [[NSTextField alloc] initWithFrame:NSMakeRect(40, 400, 300, 32)];
    [clueField setPlaceholderString:@"Your clue"];
    [view addSubview:clueField];

    [self button:@"Submit Clue" x:360 y:397 w:140 h:38 action:@selector(submitClue) tag:0];
}

- (void)submitClue {
    std::string clue = ss([clueField stringValue]);

    if (clue.empty()) {
        return;
    }

    game.submitHumanClue(clue);
    game.generateNpcClues();

    [self discussionScreen];
}

- (void)showCluesAtY:(int)y {
    int row = y;

    for (const ClueInfo& clue : game.getClues()) {
        NSString *line = [NSString stringWithFormat:@"%@: %@",
                          ns(game.getPlayers()[clue.playerIndex].name),
                          ns(clue.clue)];

        [self label:line x:40 y:row w:760 h:24 size:15 bold:NO];
        row -= 28;
    }
}

- (void)discussionScreen {
    [self clear];
    [self header];

    [self label:@"Discussion Phase" x:40 y:490 w:400 h:35 size:26 bold:YES];
    [self showCluesAtY:440];

    caseField = [[NSTextField alloc] initWithFrame:NSMakeRect(40, 120, 520, 32)];
    [caseField setPlaceholderString:@"Who seems suspicious and why?"];
    [view addSubview:caseField];

    [self button:@"Submit Case" x:580 y:117 w:140 h:38 action:@selector(submitCase) tag:0];
}

- (void)submitCase {
    if ([[caseField stringValue] length] == 0) {
        return;
    }

    [self clear];
    [self header];

    [self label:@"Cases" x:40 y:490 w:400 h:35 size:26 bold:YES];

    NSString *humanCase = [NSString stringWithFormat:@"%@: %@",
                           ns(game.getPlayers()[0].name),
                           [caseField stringValue]];

    [self label:humanCase x:40 y:440 w:800 h:24 size:15 bold:NO];

    int y = 405;

    for (int i = 1; i < game.getPlayers().size(); i++) {
        NSString *line = [NSString stringWithFormat:@"%@: %@",
                          ns(game.getPlayers()[i].name),
                          ns(game.getNpcCase(i))];

        [self label:line x:40 y:y w:800 h:24 size:15 bold:NO];
        y -= 30;
    }

    [self button:@"Vote" x:40 y:100 w:120 h:40 action:@selector(voteScreen) tag:0];
}

- (void)voteScreen {
    runoffPlayers.clear();
    [self voteScreenWithCandidates:runoffPlayers runoff:NO];
}

- (void)voteScreenWithCandidates:(std::vector<int>)candidates runoff:(BOOL)runoff {
    [self clear];
    [self header];

    [self label:(runoff ? @"Runoff Vote" : @"Vote") x:40 y:490 w:400 h:35 size:26 bold:YES];
    [self label:(runoff ? @"The vote tied. Pick one of these players." : @"Who is the Chameleon?") x:40 y:455 w:600 h:25 size:16 bold:NO];

    if (candidates.empty()) {
        for (int i = 0; i < game.getPlayers().size(); i++) {
            candidates.push_back(i);
        }
    }

    int x = 40;
    int y = 390;

    for (int index : candidates) {
        [self button:ns(game.getPlayers()[index].name)
                   x:x
                   y:y
                   w:160
                   h:40
              action:(runoff ? @selector(castRunoffVote:) : @selector(castVote:))
                 tag:index];

        x += 180;

        if (x > 700) {
            x = 40;
            y -= 55;
        }
    }
}

- (void)castVote:(NSButton *)sender {
    game.castHumanVote((int)[sender tag]);

    int winner = game.getVoteWinner(game.getVotes());
    std::vector<int> tied = game.getTiedPlayers(game.getVotes(), winner);

    if (tied.size() > 1) {
        runoffPlayers = tied;
        [self voteScreenWithCandidates:runoffPlayers runoff:YES];
        return;
    }

    [self finishRound:winner];
}

- (void)castRunoffVote:(NSButton *)sender {
    game.castHumanRunoffVote((int)[sender tag], runoffPlayers);

    std::vector<VoteInfo> runoffVotes;

    for (const VoteInfo& vote : game.getVotes()) {
        if (vote.runoff) {
            runoffVotes.push_back(vote);
        }
    }

    int winner = game.getVoteWinner(runoffVotes);
    std::vector<int> tied = game.getTiedPlayers(runoffVotes, winner);

    if (tied.size() > 1) {
        game.chameleonEscapes();
        [self resultScreen:@"The runoff tied again. The Chameleon escaped." groupWon:NO];
        return;
    }

    [self finishRound:winner];
}

- (void)finishRound:(int)accused {
    bool groupWon = accused == game.getChameleonIndex();

    game.finishRoundWithAccused(accused);

    if (groupWon) {
        NSString *message = [NSString stringWithFormat:@"Correct. %@ was the Chameleon. The word was %@.",
                             ns(game.getPlayers()[accused].name),
                             ns(game.getSecretWord())];

        [self resultScreen:message groupWon:YES];
    } else {
        NSString *message = [NSString stringWithFormat:@"Wrong. %@ was accused, but %@ was the Chameleon. The word was %@.",
                             ns(game.getPlayers()[accused].name),
                             ns(game.getPlayers()[game.getChameleonIndex()].name),
                             ns(game.getSecretWord())];

        [self resultScreen:message groupWon:NO];
    }
}

- (void)resultScreen:(NSString *)message groupWon:(BOOL)groupWon {
    [self clear];
    [self header];

    BOOL gameOver = game.isGameOver();

    NSString *title;

    if (gameOver) {
        title = game.getGroupScore() > game.getChameleonScore()
            ? @"The Group Wins The Game"
            : @"The Chameleon Wins The Game";
    } else {
        title = groupWon ? @"Group Wins The Round" : @"Chameleon Wins The Round";
    }

    [self label:title x:40 y:490 w:760 h:45 size:32 bold:YES];
    [self label:message x:40 y:445 w:820 h:30 size:16 bold:NO];

    NSString *score = [NSString stringWithFormat:@"Score: Group %d, Chameleon %d. First to %d wins.",
                       game.getGroupScore(),
                       game.getChameleonScore(),
                       game.getTargetScore()];

    [self label:score x:40 y:410 w:760 h:25 size:16 bold:YES];

    [self label:@"Vote Results" x:40 y:360 w:300 h:28 size:22 bold:YES];

    int y = 325;

    for (const VoteInfo& vote : game.getVotes()) {
        NSString *roundLabel = vote.runoff ? @"Runoff" : @"Vote";

        NSString *line = [NSString stringWithFormat:@"%@: %@ voted for %@",
                          roundLabel,
                          ns(game.getPlayers()[vote.voterIndex].name),
                          ns(game.getPlayers()[vote.targetIndex].name)];

        [self label:line x:40 y:y w:760 h:24 size:15 bold:NO];
        y -= 26;
    }

    if (!gameOver) {
        [self button:@"Next Round" x:40 y:60 w:140 h:40 action:@selector(nextRound) tag:0];
    }

    [self button:@"New Game" x:200 y:60 w:140 h:40 action:@selector(setupScreen) tag:0];
}

@end

int main(int argc, const char *argv[]) {
    @autoreleasepool {
        NSApplication *app = [NSApplication sharedApplication];
        AppDelegate *delegate = [[AppDelegate alloc] init];

        [app setDelegate:delegate];
        [app run];
    }

    return 0;
}
