#include <Novice.h>
#include <cmath>
#include <cstring>

const char kWindowTitle[] = "LE2B_22_ヘンミ_ハクト";

//==============================
// Quaternion 定義
//==============================
struct Quaternion {
  float x;
  float y;
  float z;
  float w;
};

// Quaternion の積
static Quaternion Multiply(const Quaternion &lhs, const Quaternion &rhs) {
  Quaternion r{};
  r.x = lhs.w * rhs.x + lhs.x * rhs.w + lhs.y * rhs.z - lhs.z * rhs.y;
  r.y = lhs.w * rhs.y - lhs.x * rhs.z + lhs.y * rhs.w + lhs.z * rhs.x;
  r.z = lhs.w * rhs.z + lhs.x * rhs.y - lhs.y * rhs.x + lhs.z * rhs.w;
  r.w = lhs.w * rhs.w - lhs.x * rhs.x - lhs.y * rhs.y - lhs.z * rhs.z;
  return r;
}

// 単位Quaternionを返す
static Quaternion IdentityQuaternion() {
  return Quaternion{0.0f, 0.0f, 0.0f, 1.0f};
}

// 共役Quaternionを返す
static Quaternion Conjugate(const Quaternion &q) {
  return Quaternion{-q.x, -q.y, -q.z, q.w};
}

// QuaternionのNormを返す
static float Norm(const Quaternion &q) {
  return std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
}

// 正規化したQuaternionを返す
static Quaternion Normalize(const Quaternion &q) {
  float n = Norm(q);
  if (n < 1e-6f) {

    return IdentityQuaternion();
  }
  float inv = 1.0f / n;
  return Quaternion{q.x * inv, q.y * inv, q.z * inv, q.w * inv};
}

// 逆Quaternionを返す
static Quaternion Inverse(const Quaternion &q) {
  float n = Norm(q);
  float n2 = n * n;
  if (n2 < 1e-6f) {

    return IdentityQuaternion();
  }
  Quaternion c = Conjugate(q);
  float inv = 1.0f / n2;
  return Quaternion{c.x * inv, c.y * inv, c.z * inv, c.w * inv};
}

// 表示補助
static void PrintQuatLine(int x, int y, const Quaternion &q,
                          const char *label) {
  Novice::ScreenPrintf(x, y, "%6.2f  %6.2f  %6.2f  %6.2f  : %s", q.x, q.y, q.z,
                       q.w, label);
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

  // ライブラリの初期化
  Novice::Initialize(kWindowTitle, 1280, 720);

  // キー入力結果を受け取る箱
  char keys[256] = {0};
  char preKeys[256] = {0};

  // ウィンドウの×ボタンが押されるまでループ
  while (Novice::ProcessMessage() == 0) {
    // フレームの開始
    Novice::BeginFrame();

    // キー入力を受け取る
    memcpy(preKeys, keys, 256);
    Novice::GetHitKeyStateAll(keys);

    ///
    /// ↓更新処理ここから
    ///

    ///
    /// ↑更新処理ここまで
    ///

    ///
    /// ↓描画処理ここから
    ///

    Quaternion q1 = {2.0f, 3.0f, 4.0f, 1.0f};
    Quaternion q2 = {1.0f, 3.0f, 5.0f, 2.0f};

    Quaternion identity = IdentityQuaternion();
    Quaternion conj = Conjugate(q1);
    Quaternion inv = Inverse(q1);
    Quaternion normal = Normalize(q1);
    Quaternion mul1 = Multiply(q1, q2);
    Quaternion mul2 = Multiply(q2, q1);
    float norm = Norm(q1);

    // 画面表示
    int x = 0;
    int y = 0;
    int dy = 22;

    PrintQuatLine(x, y + dy * 0, identity, "Identity");
    PrintQuatLine(x, y + dy * 1, conj, "Conjugate");
    PrintQuatLine(x, y + dy * 2, inv, "Inverse");
    PrintQuatLine(x, y + dy * 3, normal, "Normalize");
    PrintQuatLine(x, y + dy * 4, mul1, "Multiply(q1, q2)");
    PrintQuatLine(x, y + dy * 5, mul2, "Multiply(q2, q1)");
    Novice::ScreenPrintf(x, y + dy * 6, "%6.2f                          : Norm",
                         norm);

    ///
    /// ↑描画処理ここまで
    ///

    // フレームの終了
    Novice::EndFrame();

    // ESCキーが押されたらループを抜ける
    if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
      break;
    }
  }

  // ライブラリの終了
  Novice::Finalize();
  return 0;
}
