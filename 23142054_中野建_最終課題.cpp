#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <thread>
#include <chrono>
using namespace std;

class slotmachine {
private:
    int points;
    int playCount = 0;

    bool bonusJyanken(int basePoints) {
        cout << "\n=== ～ ボーナスステージ（じゃんけん）～ ===\n";
        cout << "じゃんけんしましょう！\n";
        cout << "0: グー, 1: チョキ, 2: パー を入力してください: ";

        int player;
        cin >> player;
        if (player > 2) {
            cout << "無効な入力。負けです。\n";
            return false;
        }

        int cpu = rand() % 3;
        cout << "CPUの手は...⁉ ";
        switch (cpu) {
        case 0: cout << "グー\n"; break;
        case 1: cout << "チョキ\n"; break;
        case 2: cout << "パー\n"; break;
        }

        if (player == cpu) {
            cout << "あいこです！もう一回勝負！！\n";
            return bonusJyanken(basePoints);
        }

        bool playerWin = (player == 0 && cpu == 1) ||
            (player == 1 && cpu == 2) ||
            (player == 2 && cpu == 0);

        if (playerWin) {
            cout << "負けました(´;ω;｀)！！ポイント2倍上げます！！\n";
            points += basePoints * 2;
            return true;
        }
        else {
            cout << "私の勝ち！ポイント半分になります<(｀^´)>\n";
            points += basePoints / 2;
            return false;
        }
    }

public:
    slotmachine(int startPoints) : points(startPoints) {
        srand(time(0));
    }

    void play() {
        if (points < 200) {
            cout << "ポイント不足(´;ω;｀)\n";
            return;
        }

        playCount++;

        points -= 200;

        vector<int> vec(3);

        bool bingo = (rand() % 10 == 0);

        if (bingo) {
            int n = rand() % 9 + 1;
            vec[0] = vec[1] = vec[2] = n;
        }
        else {
            for (auto& r : vec) {
                r = rand() % 9 + 1;
            }
        }

        cout << "...回転中...\n";
        for (int step = 0; step < 10; ++step) {
            vector<int> vec(3);
            for (auto& r : vec) {
                r = rand() % 9 + 1;
            }
            cout << "\r[ ";

            for (auto i = vec.begin(); i != vec.end(); ++i) {
                cout << *i << " ";
            }
            cout << "]" << flush;
            this_thread::sleep_for(chrono::milliseconds(100 + step * 20));
        }

        cout << "\r[ ";
        for (auto i = vec.begin(); i != vec.end(); ++i) {
            cout << *i << " ";
        }
        cout << "]\n";

        int baseReward = 0;

        if (bingo || (vec[0] == vec[1] && vec[1] == vec[2])) {
            baseReward = 2000;
            cout << "当たり！！" << baseReward << "ポイント獲得！！\n";


            bonusJyanken(baseReward);
        }
        else {
            cout << "残念はずれ！！\n";
        }

        cout << "現在のポイント: " << points << "\n";
        cout << "------------------------\n";
    }

    bool canPlay() const {
        return points >= 200;
    }

    int getPoints() const {
        return points;
    }

    int getPlayCount() const {
        return playCount;
    }
};

int main() {
    slotmachine game(1000);
    char choice;

    cout << "=== ★ スロットゲーム★  ===\n";
    cout << "同じ数字が3つ揃うと2000ポイント獲得！！！\n";
    cout << "1回プレイするには200ポイント必要です。\n\n";

    while (game.canPlay() && game.getPoints() < 10000) {
        cout << "[s] スタート, [e] 終了: ";
        cin >> choice;

        if (choice == 'e') break;
        if (choice == 's') {
            game.play();
        }
        else {
            cout << "無効な入力です。\n";
        }
    }

    cout << "ゲーム終了！最終ポイント: " << game.getPoints() << "\n";
    cout << "試行回数: " << game.getPlayCount() << "回\n";

    if (game.getPoints() >= 10000)
        cout << "10000ポイントに達しました！！すごすぎます！！\n";

    return 0;
}
