#pragma once
#include "raylib.h"
#include <string>
#include <vector>
#include"Item.h"
#include"SpriteDatabase.h"
#include "IBreakable.h"
#include "AudioManager.h"
#include "IMovingPlatform.h"
#include "IHazard.h"
#include "ISignalSource.h"
#include <cmath>
// ================================================================
// GameObjects.h の役割
// ---------------------------------------------------------------
// ・ステージ内で使うギミック構造体を集中定義する。
// ・更新/描画/衝突モジュールはこの共通データを参照する。
// ================================================================
class DelayedBreakBlock : public IBreakable {
public:
	Rectangle rect{};
	bool triggered = false;
	bool isBroken = false;
	float timer = 0.0f;
	float breakDelay = 0.5f;

	DelayedBreakBlock() = default;
	DelayedBreakBlock(Rectangle rect, bool triggered, bool isBroken, float timer, float breakDelay)
		: rect(rect), triggered(triggered), isBroken(isBroken), timer(timer), breakDelay(breakDelay) {}

	bool IsBroken()const override {
		return isBroken;
	}

	void UpdateBreak(float dt, AudioManager& audio) {
		if (!triggered || isBroken)return;
		timer += dt;

		if (timer >= breakDelay) {
			AudioPlaySfx(audio, SfxId::crackRock);
			isBroken = true;
		}
	}
};

//壊せるブロック
struct BreakableBlock : public IBreakable {
	Rectangle rect{};
	bool isBroken = false;

	BreakableBlock() = default;

	BreakableBlock(Rectangle rect, bool isBroken = false)
		: rect(rect), isBroken(isBroken) {}

	bool IsBroken() const override {
		return isBroken;
	}

	void OnContact(const ContactInfo& contact, AudioManager& audio) override {
		if (isBroken) return;

		if (contact.type == BreakContactType::UpwardHit) {
			isBroken = true;
			AudioPlaySfx(audio, SfxId::se_naguru);
		}
		else if (contact.type == BreakContactType::BallHit) {
			isBroken = true;
		}
	}
};

//アイテムブロック
struct ItemBlock {
	Rectangle rect;
	bool isActive = false;//アイテムが出現したか
	ItemType spawnType = ItemType::jumpPotion;
	bool hasSpawned = false;//アイテムが出現済みか
};

//透明ブロック
struct ClearBlock {
	Rectangle rect;
	bool clearflag = false;
};
//透明ブロック（横）
struct ClearBlockX {
	Rectangle rect;
	bool clearflag = false;

};
//スイッチによって動作する床
struct SwitchPlatform {
	Rectangle rect;
	Rectangle SwitchRect;//スイッチの当たり判定
	Vector2 speed;//移動速度
	float MaxY;//最大移動距離200t
	float startY;//初期位置
	float MaX;//最大移動距離200t
	float startX;//初期位置
	bool switchedOn;

};
//わかれる床のデータ
struct SplitPlatform {
	Rectangle baseInit;//初期化用
	Rectangle base;//分かれる前の床    
	Rectangle left;//分かれたあとの左と右
	Rectangle right;//分かれたあとの左と右

	bool triggered;//踏まれたか
	float offsetX;//どれだけ離れるか
	float maxGap;//最大離れる距離
	float splitSpeed;//分離速度

};

//カーソル追従床
struct CursorPlatform {
	Rectangle rect;
	float followSpeed;//追従速度
	float maxDistance;
	bool isActive;
	bool isDragging = false;
	bool onGround = false;

	Vector2 GetCenter() const {
		return {
			rect.x + rect.width / 2,
			rect.y + rect.height / 2
		};
	}

	bool UpdateDragState(Vector2 mousePos, bool mouseDown) {
		bool mouseOnPlatform = CheckCollisionPointRec(mousePos, rect);
			if (mouseDown && mouseOnPlatform && isDragging) {
				isDragging = true;
			}
			if (!mouseDown) {
			    isDragging =  false;
			}
			return false;
	}

	void UpdateMotion(Vector2 mousePos, float dt) {
		if (isDragging && !onGround) {
			Vector2 center = GetCenter();

			// マウス位置と床の中心位置の差分ベクトルを計算
			Vector2 dir = {
				mousePos.x - center.x,
				mousePos.y - center.y
				/*  x が正なら、カーソルは床の右側にある
					x が	負なら、カーソルは床の左側にある
					y が正なら、カーソルは床の下側にある
					y が負なら、カーソルは床の上側にある*/
			};
			float dis = sqrt(dir.x * dir.x + dir.y * dir.y);//距離を計算

			if (dis > 1.0f) {
				//正規化
				dir.x /= dis;
				dir.y /= dis;

				float moveDist = followSpeed * dt;//移動距離 = 速度 × 時間

				if (moveDist > maxDistance) {
					moveDist = maxDistance;
				}

				rect.x += dir.x * moveDist;
				rect.y += dir.y * moveDist;
			}

		}
	}

};

//カーソルによって作動
struct CursorBottom {
	Rectangle rect;
	float maxDistance;//カーソルからどれだけ離れたら作動するか
	bool isActive;

	int targetRollingBall = -1;
	bool oneShot = true;
	bool triggered = false;//一度作動したら作動しない

	Vector2 GetCenter() const {
		return {
			rect.x + rect.width / 2,
			rect.y + rect.height / 2
		};
	}
	bool UpdateClickState(Vector2 mousePos, bool mouseClicked) {
		bool mouseOnBottom = CheckCollisionPointRec(mousePos, rect);
		// ホバー状態の更新
		isActive = mouseOnBottom;
		// 発動済みなら再クリック不可
		if (oneShot && triggered) {
			return false;
		}
    	// クリック判定
		if (mouseClicked && mouseOnBottom) {
			triggered = true;
			return true;
		}
		return false;
	}
};


//磁石（引き寄せ）
struct Magnet {
	Rectangle rect;
	float Force;
	float maxDistance;
	bool isActive;
	bool isDragging = false;
	bool triggerd = false;

	Vector2 GetCenter() const {
		return {
			rect.x + rect.width / 2,
			rect.y + rect.height / 2
		};
	}

	void UpdateActivation(Vector2 mousePos, bool mouseDown) {
		bool mouseOnMagnet = CheckCollisionPointRec(mousePos, rect);

		if (mouseOnMagnet && mouseDown) {
			isActive = true;
			triggerd = true;
		}
		else if (!mouseDown) {
			isActive = false;
			triggerd = false;
		}
	}

	void ApplyForce(const Rectangle& player, Vector2& velocity) {
		if (!isActive) return;
		Vector2 magnetCenter = GetCenter();
		Vector2 playerCenter = { player.x + player.width / 2,
								 player.y + player.height / 2 };
		Vector2 dir = { magnetCenter.x - playerCenter.x,magnetCenter.y - playerCenter.y };
		float dis = sqrt(dir.x * dir.x + dir.y * dir.y);
		if (dis > 1.0f) {
			dir.x /= dis;
			dir.y /= dis;
			float movedis = Force;
			if (dis > maxDistance) {
				isActive = false;
			}
			else {
				velocity.x += dir.x * movedis;
				velocity.y += dir.y * movedis;
			}
		}
	}
};


//氷床
struct IcePlatform {
	Rectangle rect;
	float friction;        // 摩擦係数
	float iceAccel;        // 現在の滑り速度
	float maxSlideSpeed;   // 最大滑り速度
};

//移動低下床
struct MoveDownPlatform {
	Rectangle rect;
};

//移動上昇床
struct MoveUpPlatform {
	Rectangle rect;
};

//触れると吹っ飛ばす壁
struct KnockBackWall {
	Rectangle rect;
	float startX;
	Vector2 knockBackVelocity;//吹っ飛ばす速度
	bool onTouch = false;//触れたか
	bool twiceTouch = false;//二回目に触れたか
	bool iswithdraw = false;//引っ込んでいるか
	bool isRetrun = false;
	float timer = 0.0f;
	float delay = 0.1f;
	float withdraw = 5.0f;//どれくらい壁が引っ込むか
	float stoptimer = 0.0f;
	float limitStop = 0.1f;

	int touchDirection = 0; // 1:右から触れた, -1:左から触れた

	Vector2 getRectposition() const {
		return {
			rect.x, rect.y
		};
	}
};


//ジャンプ台
struct JumpPlatfrom {
	Rectangle rect;
	Vector2 jumpVelocity;
	float startY;
	float stopTimer = 0.4f;
	float timer = 0.0f;
	float delay = 0.1f;
	float withdraw = 3.0f;
	float limitStop = 0.5f;
	float jumpSpeed = 200.0f;
	bool twiceTouch = false;
	bool onTouch = false;
	bool isReturn = false;
	bool isWithdraw = false;

};
//プレイヤーが持ち運べるばね
struct Spring {
	Rectangle rect;
	Vector2 bounceVelocity;
	bool isActive;
	bool pickedUpByPlayer;
};

//人が入ると発射する砲台
struct BatteryHuman {
	Rectangle rect;
	Vector2 BatteryVelocity;
	bool onEnter = false;
	bool isReturn = false;
	bool onLeft = false;
	bool onRight = false;
	float timer = 0.0f;
	float delay = 0.5f;
};

//乗ると動く床のデータ(x方向)
struct MovePlatformX :public IMovingPlatform{
	float moveSpeed = 0.0f;
	float moveDistance = 0.0f;
	float timer = 0.0f;
	float delay = 0.0f;
	bool triggerd = false;
	bool ismoved = false;
	bool onplayer = false;
	Rectangle rect{};
	float initialX = 0.0f;
	float prevX = 0.0f;

	Rectangle GetBounds() const override {
		return rect;
	}
	void UpdateMotion(float dt)override {
		prevX = rect.x;
		if (ismoved) {
			rect.x += moveSpeed * dt;

			if (rect.x >= initialX + moveDistance) {
				rect.x = initialX + moveDistance;
			}
		}
	}

Vector2 GetDelta() const override {
	return { rect.x - prevX, 0.0f };
}
};

struct MovePlatformYXY {//縦に動いた後に横に動き盾に動く床
	float moveSpeedY1;
	float moveDistanceY1;
	float moveDistanceX2;
	float moveDistanceY3;
	float timer;
	float delay;
	bool onplayer;//プレイヤーが乗っているか
	float initialX;  // 初期X座標
	float initialY;  // 初期Y座標
	Rectangle rect;
	float prevY1;     // 前フレームのY座標（移動量計算用）
	float prevX2;
	float prevY3;
	bool isMovingY1 = false; // 最初はY方向に動く
	bool isMovingX2 = false; // 次にX方向に動く
	bool isMovingY3 = false; // 最後にY方向に動く
	bool triggerd = false; // 一度踏まれたか
	bool isMoving = false; // 現在移動中か
};

//動くとげ
struct MoveHazard :public IHazard{
	Rectangle rect{};
	bool ismoved = false;
	bool triggerd = false;
	float raiseHeight = 0.0f;//どれだけあがるか
	float startY = 0.0f;     //初期Y（引っ込んでる値）
	float moveSpeed = 0.0f;
	MoveHazard() = default;
	MoveHazard(Rectangle rect,bool ismoved,bool triggerd,float raiseHeight,float startY,float moveSpeed)
		:rect(rect),ismoved(ismoved),triggerd(triggerd),raiseHeight(raiseHeight),startY(startY),moveSpeed(moveSpeed){}

	bool HitPlayer(const Rectangle& player)const override {
		return CheckCollisionRecs(player, rect);
	}

	bool ShouldTrigger(const Rectangle& player)const {
		bool overlapX = (player.x + player.width > rect.x) && (player.x < rect.x + rect.width);
		if (!overlapX)return false;
		float playerBottom = player.y + player.height;
		float hazardtop = rect.y;
		const float tolerance = 60.0f;
		bool nearTop(playerBottom >= hazardtop - tolerance && playerBottom <= hazardtop + tolerance);
		bool fromAdobe = (player.y < hazardtop);
		return nearTop && fromAdobe;
	}

	void UpdateMotion(const Rectangle& player, float dt) {
		if (!triggerd && ShouldTrigger(player)) {
			triggerd = true;
		}
		if (triggerd) {
			float targetY = startY - raiseHeight;
			rect.y -= moveSpeed * dt;
				if (rect.y < targetY) {
					rect.y = targetY;
					triggerd = false;
				}
		}
	}
};

//動くとげY拡張
struct MoveHazardExtentionY {
	Rectangle rect;
	bool ismoved;
	bool triggerd;
	float raiseHeight;//どれだけあがるか
	float startY;     //初期Y（引っ込んでる値）
	float moveSpeed;
	int dir = 1;//移動方向
};

//おちてくるとげ
struct MoveDownHazardExtentionY {
	Rectangle rect;
	bool ismoved;
	bool triggerd;
	float raiseHeight;//どれだけあがるか
	float startY;     //初期Y（引っ込んでる値）
	float moveSpeed;
	int dir = 1;//移動方向
	float tolelance = 5.0f;//許容値
};
//動くとげX(ｙ厳密)
struct MoveHazardRightX {
	Rectangle rect;
	bool ismoved;
	bool triggerd;
	float raiseWidth;//どれだけ出るか
	float startX;     //初期Y（引っ込んでる値）
	float moveSpeed;
	float timer;
	float delay;
	int dir = 1;//出現方向（1=右, -1=左）
	float toleranceX = 24.0f;//感知するX方向の許容範囲（プレイヤーが近づいたと判定する距離）
	float toleranceY = 24.0f;//感知するY方向の許容範囲（プレイヤーが近づいたと判定する距離）
};

//追尾するとげ
struct TrackingHazard :public IHazard{
	Rectangle rect{};
	Vector2 startPos{};
	float speed = 0.0f;
	float trackingRange = 0.0f;
	float maxDistance = 0.0f;//最大追尾距離
	bool isTracking = false;//追尾中か
	bool returnToStart = false;//元の位置に戻るか

	TrackingHazard() = default;
	TrackingHazard(Rectangle rect,Vector2 startPos,float speed,float trackingRange,float maxDistance,bool isTracking,bool returnToStart)
     :rect(rect),startPos(startPos),speed(speed),trackingRange(trackingRange),maxDistance(maxDistance),isTracking(isTracking),
		returnToStart(returnToStart){}

	bool HitPlayer(const Rectangle& player)const override{
		return CheckCollisionRecs(player, rect);
	}

	void UpdateMotion(const Rectangle& player, float dt) {
		Vector2 playerCenter = { player.x + player.width / 2,
								player.y + player.height / 2 };
		Vector2 thCenter = { rect.x + rect.width / 2,
							rect.y + rect.height / 2 };
		//===========プレイヤーと追尾とげの中心間ベクトル===========
		float dx = playerCenter.x - thCenter.x;
		float dy = playerCenter.y - thCenter.y;

		float distance = sqrtf(dx * dx + dy * dy);
		//===========とげとスタート位置間ベクトル===========
		float dxStart = startPos.x - thCenter.x;
		float dyStart = startPos.y - thCenter.y;
		float distanceStart = sqrtf(dxStart * dxStart + dyStart * dyStart);
		//=====追尾中============
		if (distance <= trackingRange) {
			isTracking = true;
			returnToStart = false;
			if (distance >= 1.0f) {
				float dirX = dx / distance;//単位ベクトル化
				float dirY = dy / distance;
				float moveX = dirX * speed * dt;
				float moveY = dirY * speed * dt;
				rect.x += moveX;
				rect.y += moveY;
			}
		}
		//=====追尾範囲外==========
		else if (distance > trackingRange) {
			isTracking = false;
			returnToStart = true;

			if (distanceStart >= 1.0f) {
				float  dirStartX = dxStart / distanceStart;
				float  disSartY = dyStart / distanceStart;
				float moveStartX = dirStartX * speed * 0.5f * dt;
				float moveStartY = disSartY * speed * 0.5f * dt;
				rect.x += moveStartX;
				rect.y += moveStartY;
			}
		}
		else {
			//元の位置に戻る
			rect.x = startPos.x;
			rect.y = startPos.y;
		    returnToStart = false; 
		}
	}
};

//スパイク型トランポリン
struct SpikeBouncer {
	Rectangle rect;
	Vector2 bounceVelosity;
	float startY;
	float stopTimer = 0.4f;
	float timer = 0.0f;
	float delay = 0.1f;
	float compress = 5.0f;//どれだけ圧縮するか
	float limitStop = 0.5f;//圧縮している時間
	bool twiceTouch = false;
	bool onTouch = false;
	bool isCompressing = false;

};
// 落下床のデータ
struct FallingPlatform :public IMovingPlatform{
	Rectangle rect{};
	bool isfalling = false;
	bool triggered = false;
	float fallDelay = 0.0f;
	float timer = 0.0f;
	float fallSpeed = 0.0f;
	int detectMode = 0;
	
	Vector2 delta{};
	FallingPlatform() = default;

	FallingPlatform(Rectangle rect, bool isfalling = false, bool triggered = false, float fallDelay = 0.0f, float timer = 0.0f, float fallSpeed = 0.0f, int detectMode = 0)
		: rect(rect), isfalling(isfalling), triggered(triggered), fallDelay(fallDelay), timer(timer), fallSpeed(fallSpeed), detectMode(detectMode) {}

	Rectangle GetBounds() const override {
		return rect;
	}

	void UpdateMotion(float dt)override {
		Vector2 prevPos = { rect.x,rect.y };
		if (isfalling) {
			rect.y += fallSpeed * dt;
		}
		delta = { rect.x - prevPos.x,rect.y - prevPos.y };
	}
	Vector2 GetDelta()const override {
		return delta;
	}

};

//往復上昇床
struct UpDownPlatform :public IMovingPlatform{
	Rectangle rect{};
	bool isrising = false;
	float riseHeight = 0.0f; // 上昇高さ
	float riseSpeed = 0.0f;  // 上昇速度
    float fallSpeed = 0.0f;  // 下降速度
	float upperY = 0.0f;     // 上昇限界Y座標
	float lowerY = 0.0f;     // 下降限界Y座標
	float timer = 0.0f;       // 経過時間
	float stopTimer = 0.0f;      // 停止時間
	bool goingUp = false; // 上昇中か
	bool onUpDownPlatform = false; // 上昇下降中か

	Vector2 delta{};

	Rectangle GetBounds() const override {
		return rect;
	}
	void UpdateMotion(float dt)override {
		Vector2 prevPos = { rect.x,rect.y };
		if (isrising) {
			if (goingUp) {
				rect.y -= riseSpeed * dt;
				if (rect.y < upperY) {
					rect.y = upperY;
					timer += dt;
					if (timer > stopTimer) {
						goingUp = false;
						timer = 0.0f;
					}
				}
			}
			else {
				rect.y += fallSpeed * dt;
				if (rect.y > lowerY) {
					rect.y = lowerY;
					timer += dt;
					if (timer > stopTimer) {
						timer = 0.0f;
						goingUp = true;
					}
				}
			}
		}
		delta = { rect.x - prevPos.x,rect.y - prevPos.y };
	}
	Vector2 GetDelta() const override {
		return delta;
	}
};

//円軌道床
struct CirclePlatform :public IMovingPlatform{
	Vector2 vel = { 0.0f,0.0f };//速度
	Vector2 center{}; // 回転中心
	float radius = 0.0f;
	float angle = 0.0f;
	float angleSpeed = 0.0f;
	float armLength = 0.0f;
	bool onPlayer = false;
	Vector2 prevPos = { 0.0f,0.0f };//前のフレームの位置
	Vector2 getRectposition() const {
		return{
			center.x + armLength * cosf(angle),
			center.y + armLength * sinf(angle),
		};
	}
	// 当たり判定用
	Rectangle GetRect() const {
		Vector2 pos = getRectposition();
		return Rectangle{
			pos.x - radius, pos.y - radius, radius * 4, radius * 4
		};
	}
	Rectangle GetBounds() const override {
		return GetRect();
	}
	void UpdateMotion(float dt) override {
		prevPos  = getRectposition();
		angle += angleSpeed * dt;
		if (angle > 2.0 * PI) {
			angle -= 2.0f * PI;
		}
		else if (angle < 0.0f) {
			angle += 2.0f * PI;
		}
		Vector2 newPos = getRectposition();
		vel = { newPos.x - prevPos.x,newPos.y - prevPos.y };
	}

	Vector2 GetDelta() const override {
		return vel;
	}
};

// 上昇床のデータ
struct UpRisingPlatform {
	Rectangle rect;
	bool isrising;
	bool triggered;   // 一回踏まれたか
	float riseDelay;  // 踏んでから上がるまで
	float timer;      // 経過時間
	float riseSpeed;  // 上昇速度
	float timeOnUpRising; // 上昇床に乗っている時間


};

//回転する鉄球
struct RotatingBall:public IHazard {
	Vector2 center{};   // 回転中心
	float radius = 0.0f;     // 回転半径
	float angle = 0.0f;      // 現在の角度（ラジアン）
	float angularSpeed = 0.0f; // 角速度（ラジアン/秒）
	float armLength = 0.0f;   // アームの長さ

	RotatingBall() = default;
	RotatingBall(Vector2 center,float radius,float angle,float angularSpeed,float armLength)
		:center(center),radius(radius),angle(angle),angularSpeed(angularSpeed),armLength(armLength){}

	Vector2 GetBallPosition() const {
		return{
			center.x + armLength * cosf(angle),
			center.y + armLength * sinf(angle),
		};
	}
	bool HitPlayer(const Rectangle& player)const override{
		return CheckCollisionCircleRec(GetBallPosition(), radius, player);
	}
	void UpdateMotion(float dt)  {
		angle += angularSpeed * dt;
		// 0〜2πの範囲に収める（角度の正規化）
		if (angle > 2.0f * PI) angle -= 2.0f * PI;
		if (angle < 0.0f) angle += 2.0f * PI;
	}

};

//回転する鉄球
struct MoveRotatingBall {
	Vector2 center;   // 回転中心
	float radius;     // 回転半径
	float angle;      // 現在の角度（ラジアン）
	float angularSpeed; // 角速度（ラジアン/秒）
	float armLength;   // アームの長さ
	bool onGround = false;
	bool isFalling = false;
	bool reverse = false;
	float gravity = 1600.0f;
	Vector2 vel = { 0.0f,0.0f };//速度

	Vector2 GetBallPosition() const {//直行座標(x,y)
		return{
			center.x + armLength * cosf(angle),
			center.y + armLength * sinf(angle),
		};
	}
	Rectangle GetRect() const {
		Vector2 ballPos = GetBallPosition();
		return Rectangle{
			ballPos.x - radius,
			ballPos.y - radius,
			radius * 2,
			radius * 2
		};
	}
};

//床を転がる鉄球
struct RollingBall :public IHazard{
	Vector2 center{0.0f,0.0f};
	float radius = 0.0f;
	float angle = 0.0f;//現在の角度
	float angularSpeed = 0.0f;//角速度

	Vector2 vel{0.0f,0.0f};
	float gravity = 1600.0f;
	bool onGround = false;
	float rollSpeed = 0.0f;//転がる速度
	float rollDerection =0.0f; // 1.0f: 右回り, -1.0f: 左回り


	//カーソルボタントリガー待機
	bool waitForCursorClick = false;
	bool activated = true;

	RollingBall(Vector2 center,float radius,float angle,float angularSpeed,Vector2 vel,float gravity,bool onGround,float rollSpeed,float rollDerection)
		:center(center),radius(radius), angle(angle), angularSpeed(angularSpeed), vel(vel), gravity(gravity), onGround(onGround),
		rollSpeed(rollSpeed),rollDerection(rollDerection){}
	RollingBall() = default;
	// 当たり判定用
	Rectangle GetRect() const {
		return {
			center.x - radius,
			center.y - radius,
			radius * 2,
			radius * 2
		};
	}

	bool HitPlayer(const Rectangle& player)const override{
		return CheckCollisionCircleRec(center, radius, player);
	}

	void UpdateMotion(float dt) {
		if (waitForCursorClick && !activated) {
			return;
		}

		if (!onGround) {
			vel.y += gravity * dt;//新しい速度 = 現在の速度 + 重力 × 時間
			center.y += vel.y * dt;//新しい位置 = 現在の位置 + 速度 × 時間
		}
		if (onGround) {
			center.x += rollSpeed * rollDerection * dt;//転がる処理
			//移動距離 = 速度 × 方向 × 時間
			float deltaAngle = (rollSpeed * rollDerection * dt) / radius;
			angle += deltaAngle;

			if (angle > 2.0f * PI) angle -= 2.0f * PI;
			if (angle < 0.0f) angle += 2.0f * PI;
		}
	}
};


//落下文字
struct FallingText {
	bool sensed = false;//感知したか
	bool isFalling = false;
	bool onGround = false;
	float fallDelay = 0.2f;
	float timer = 0.0f;
	float fallSpeed;
	int fontSize = 48;

	Rectangle rect{ 0,0,0,0 };//当たり判定
	Vector2 vel = { 0.0f,0.0f };//速度
	float gravity = 1600.0f;

	int padding = 0;//余白
	float tolerance = 300.0f;//感知範囲

	std::string text = "SAFE";
	Vector2 pos{ 0,0 };

	Font font = { 0 };

	void Init(Vector2 pos_, Font font_) {
		pos = pos_;
		font = font_;
		RecalcRect();
	}

	void RecalcRect() {
		if (font.texture.id == 0) {
			// フォントが未設定なら既定フォントで測る（安全策）
			Vector2 size = MeasureTextEx(GetFontDefault(), text.c_str(), (float)fontSize, 0.0f);
			rect = { pos.x, pos.y, size.x, size.y };
		}
		else {
			Vector2 size = MeasureTextEx(font, text.c_str(), (float)fontSize, 0.0f);
			rect = { pos.x, pos.y, size.x, size.y };
		}
	}

	Rectangle GetRect() const {
		// 修正：y を返すようにし、幅と高さに padding*2 を加える（左右上下対称）
		return Rectangle{
			rect.x - (float)padding,
			rect.y - (float)padding,
			rect.width + (float)padding * 2,
			rect.height + (float)padding * 2
		};
	}
};

// ボタンブロック（下から叩くとブロックが出現）
struct ButtonBlock {
	Rectangle buttonRect;       // ボタン本体（叩かれる側）
	std::vector<Rectangle> blockRects;      // 出現するブロックの位置
	bool activated = false;     // 叩かれたか
};

// 重力ブロック
struct GravityBlock {
	Rectangle rect;
};

//奥行きドア（手前と奥をつなぐ）
struct LayerDoor {
	Rectangle frontRect;   // 手前側のドア
	Rectangle backRect;    // 奥側のドア
};

//エレベーター（上キーで自動上昇、下キーで自動下降）
struct Elevator {
	Rectangle rect;          // エレベーター床
	float upperY;            // 上限Y座標
	float lowerY;            // 下限Y座標
	float speed;             // 移動速度
	bool goingUp = false;    // 上昇中か
	bool goingDown = false;  // 下降中か
	bool onPlayer = false;   // プレイヤーが乗っているか
};

// 触れると壊れるブロック
// 触れると壊れるブロック
struct TouchBreakBlock : public DelayedBreakBlock {
	TouchBreakBlock() = default;

	TouchBreakBlock(Rectangle rect, bool triggered = false, bool isBroken = false, float timer = 0.0f, float breakDelay = 0.5f)
		: DelayedBreakBlock(rect, triggered, isBroken, timer, breakDelay) {}

	void OnContact(const ContactInfo& contact, AudioManager& audio) override {
		if (isBroken) return;

		triggered = true;
	}
};

//下から触れただけで壊れるブロック
struct BottomBreakBlock :public DelayedBreakBlock{
	BottomBreakBlock() = default;

	BottomBreakBlock(Rectangle rect, bool triggered = false, float breakDelay = 0.5f, bool isBroken = false, float timer = 0.0f)
		: DelayedBreakBlock(rect, triggered, isBroken, timer, breakDelay) {}
	void OnContact(const ContactInfo& contact, AudioManager& audio) override {
		if (isBroken) return;

		if (contact.type == BreakContactType::BottomOverlap) {
			triggered = true;
		}
	}

};
// 退出ドア
struct ExitDoor {
	Rectangle rect;
	int targetStage;
};

//コメントブロック（触れるとおじさんがコメントする／当たり判定なし）
struct CommentBlock {
	Rectangle rect;
	std::string message;     // 表示するコメント
	float duration = 3.0f;   // 表示秒数
	bool triggered = false;  // 一度発動したか
	float cooldown = 0.0f;   // 再発動までのクールダウン
};

//クレーン発射台
struct CraneLaunchPad {
	Rectangle rect;
	float launchVelY = -900.0f;
	bool triggered = false;
};

//クレーン状態
enum class CraneState { IDLE, DESCENDING, GRABBING, CARRYING, DONE };

//クレーン（天井ギミック）
struct Crane {
	Rectangle bodyRect;      // クレーンの本体（描画・判定用）
	float armLength = 0.0f;  // 現在のアーム長さ（天井からの距離）
	float maxArmLength = 200.0f;
	float detectRangeX = 80.0f;  // 横方向の感知範囲
	float descendSpeed = 300.0f;
	float carrySpeedX = 400.0f;
	int carryDir = 1;            // 1=右, -1=左
	float carryDist = 1000.0f;// 持ち去る距離
	float carriedX = 0.0f;
	float ceilingY = 0.0f;
	Rectangle playerRect = {};   // main.cppから毎フレーム更新するプレイヤー矩形
	CraneState state = CraneState::IDLE;
};

//ワープホール
struct Warp {
	Rectangle rect;
	Vector2 place;//指定の位置
	bool warped = false;
};

//一時的に出現する床
struct TempFloor {
	Rectangle rect;
	float timer = 0.0f;
	float showSec = 100.0f;
	bool visible = false;//表示されているか
};

struct TempFloorSwitch {
	Rectangle rect;
	int targetFloor = -1;
	bool oneShot = true;//一度だけ作動するか
	bool triggered = false;//一度踏まれたか
	bool hover = false;//カーソルが上にあるか
};

struct DecorArrow {
	Rectangle rect;
	float angleDeg = 0.0f;
};

struct DecoSprite {
	Rectangle rect;
	SpriteId spriteId = SpriteId::None;  // 描画に使う画像パーツ
	int eventId = 0;
	float rotation = 0.0f;
	bool flipX = false;
	bool flipY = false;
	bool drawFront = false;
};

enum class EventActionType {
	None = 0,//何もしない
	ChengeSprite,//スプライトを変える
	ChacgeJumpKey,//ジャンプキーを変える
	ChangeSpriteAndJumpKey,//スプライトとジャンプキーを変える
};
struct Stage;

struct EventChanger {
	Rectangle rect;
	int targetEventId = 0;//対象のイベントID

	SpriteId changedSpriteId = SpriteId::None;//変更後のスプライトID

	int jumpMode = -1;//ジャンプモードを変える（0=通常, 1=二段ジャンプ, 2=ジャンプ不可）
	int inputSignalId = 0;//入力信号ID

	// 0なら従来どおりプレイヤー接触で発動
	// 1以上なら指定された信号で発動
	bool restoreOnExit = true;//退出時に元の状態に戻すか
	bool oneShot = false;//一度だけ作動するか
	bool triggered = false;//一度作動したか
	bool playerWasInside = false;//プレイヤーが中にいるか
	bool signalWasActive = false;//信号がアクティブか
	SpriteId originalSpriteId = SpriteId::None;//元のスプライトID
	int originalJumpMode = 0;//元のジャンプモード
	bool originalStateSaved = false;//元の状態を保存したか
public:
	void Update(Stage& stage, const Rectangle& playerRect);
private:
	void ApplyEventChanger(Stage& stage);
	void RestoreEventChanger(Stage& stage);

};

enum class DragPieceState {
	FREE,//自由状態
	DRAGGING,//ドラッグ中
	SNAPPING,//スナップ中
	SNAPPED,//スナップ完了
	RETURNING,//元の位置に戻る
};
// ドラッグ可能なパズルピース
struct DragPiece {
	Rectangle rect = {};
	Rectangle initialRect = {};// 初期位置を保持するための矩形

	SpriteId spriteId = SpriteId::None;
	float rotation = 0.0f;
	bool flipX = false;
	bool flipY = false;

	int groupId = 0;// 同じグループのピースは同時にスナップ可能
	int pieceId = 0;// ピースのID（スナップ判定用）

	int currentSlotId = -1;// 現在のスロットID
	int dragOriginSlotId = -1;// ドラッグ開始時のスロットID

	DragPieceState state = DragPieceState::FREE;

	Vector2 dragOffset = {};// ドラッグ開始時のマウス位置とピース位置の差
	Vector2 moveStart = {};// 移動開始位置
	Vector2 moveTarget = {};// 移動目標位置

	float moveTimer = 0.0f;
	float moveDuration = 0.15f;// 移動にかかる時間（秒）d
	float effectTimer = 0.0f;// エフェクト用タイマー

	bool returnOnMiss = true;// スナップ失敗時に元の位置に戻るか
	bool allowSwap = true;// スナップ失敗時に他のピースと入れ替え可能か
	bool lockOnSolve = true;// 正解スロットにスナップしたらロックするか
	bool locked = false;// ロック状態（正解スロットにスナップ済みか）

	float GetDistanceFromInitialRect() const {
		const Vector2 currentCenter = {
			rect.x + rect.width * 0.5f,
			rect.y + rect.height * 0.5f
		};

		const Vector2 initialCenter = {
			initialRect.x + initialRect.width * 0.5f,
			initialRect.y + initialRect.height * 0.5f
		};

		const float dx = currentCenter.x - initialCenter.x;
		const float dy = currentCenter.y - initialCenter.y;

		return sqrtf(dx * dx + dy * dy);
	}

	void BeginDrag(Vector2 mouseWorld) {
		state = DragPieceState::DRAGGING;
		dragOffset = { mouseWorld.x - rect.x,
		mouseWorld.y - rect.y };
	}
	void UpdateDraggedPiecePosition(Vector2 mouseWorld) {
		rect.x = mouseWorld.x - dragOffset.x;
		rect.y = mouseWorld.y - dragOffset.y;
	}
	void StartPieceMove(Vector2 target, DragPieceState nextState) {
		moveStart = { rect.x, rect.y };
		moveTarget = target;
		moveTimer = 0.0f;
		moveDuration = 0.15f;
		state = nextState;
	}
	void UpdateDragPieceAnimation(float dt) {
		if (effectTimer > 0.0f) {effectTimer -= dt;}

		if (state != DragPieceState::SNAPPING &&state != DragPieceState::RETURNING) {
			return;}

		moveTimer += dt;

		float t = moveDuration > 0.0f? moveTimer / moveDuration: 1.0f;

		if (t > 1.0f) {t = 1.0f;}

		const float eased = 1.0f - powf(1.0f - t, 3.0f);

		rect.x =moveStart.x +(moveTarget.x - moveStart.x) * eased;

		rect.y =moveStart.y +(moveTarget.y - moveStart.y) * eased;

		if (t < 1.0f) {return;}

		rect.x = moveTarget.x;
		rect.y = moveTarget.y;

		if (state == DragPieceState::SNAPPING) {
			state = DragPieceState::SNAPPED;
			effectTimer = 0.18f;
		}
		else {
			state = currentSlotId >= 0
				? DragPieceState::SNAPPED
				: DragPieceState::FREE;
		}
	}

};

// スナップ可能なスロット
struct SnapSlot {
	Rectangle rect = {};// スロットの矩形

	SpriteId spriteId = SpriteId::None;// スロットに表示するスプライトID
	float rotation = 0.0f;// スロットの回転角度（度数法）
	bool flipX = false;// スロットの水平反転
	bool flipY = false;// スロットの垂直反転 

	int groupId = 0;// 同じグループのスロットは同時にスナップ可能
	int slotId = 0;// スロットのID（スナップ判定用）

	int requiredPieceId = 0;// このスロットにスナップするために必要なピースID
	int occupiedPieceId = -1;// 現在スロットに占有されているピースID（-1=空き）

	float snapRadius = 60.0f;// スナップ判定半径

	bool showGuide = true;// ガイド表示するか
	bool lockOnCorrect = false;// 正解スロットにスナップしたらロックするか
	bool highlighted = false;// ハイライト表示中か

	float effectTimer = 0.0f;// エフェクト用タイマー
	Vector2 GetCenter()const {
		return{ rect.x + rect.width*0.5f,rect.y + rect.height *0.5f};
	}
	Vector2 GetPiecePositionInSlot(const DragPiece& piece) {
		return {
			rect.x + (rect.width - piece.rect.width) * 0.5f,
			rect.y + (rect.height - piece.rect.height) * 0.5f
		};
	}
	float GetDistanceToPiece(const DragPiece& piece)const {
		const Vector2 slotCenter = GetCenter();
		const Vector2 pieceCenter = {
			piece.rect.x + piece.rect.width * 0.5f,
			piece.rect.y + piece.rect.height * 0.5f
		};
		const float dx = pieceCenter.x - slotCenter.x;
		const float dy = pieceCenter.y - pieceCenter.y;
	return sqrtf(dx * dx + dy * dy);
		
	}
	// ピースが配置されているか
	bool IsOccupied() const {
		return occupiedPieceId != -1;
	}

	// 正解となるピースが指定されているか
	bool HasRequiredPiece() const {
		return requiredPieceId >0;
	}

	// 正しいピースが配置されているか
	bool IsCorrect() const {
		return HasRequiredPiece() && occupiedPieceId == requiredPieceId;
	}

	// ピースの登録
	void Occupy(int pieceId) {
		occupiedPieceId = pieceId;
	}

	// ピースの登録解除
	void ClearOccupancy() {
		occupiedPieceId = -1;
	}
	// エフェクトを開始する
	void StartEffect() {
		effectTimer = 0.25f;
	}

	// エフェクトの再生時間を更新する
	void UpdateEffect(float dt) {
		if (effectTimer > 0.0f) {
			effectTimer -= dt;
		}
	}

	// エフェクトが再生中か判定する
	bool IsEffectActive() const {
		return effectTimer > 0;
	}
};

struct DistanceTriggerPiece :public ISignalSource{
	DragPiece drag;
	int outputSignalId = 0;
	float detachDistance = 80.0f;//離れた距離
	float reattachDistance = 30.0f;//未発動状態から発動状態になる距離
	/*80ピクセル以上離れると発動
	  30ピクセル以内へ戻ると解除
	  同じ距離にすると、境界付近で次のように細かく切り替わる可能性があります。
	  ON → OFF → ON → OFF
	  そのため、発動距離と解除距離を分ける*/
	bool detached = false;//現在初期位置から外れているか

	int GetSignalId()const override {
		return outputSignalId;
	}
	bool IsSignalActive() const override {
		return detached;
	}

	void UpdateDistanceTriggerState() {
		const float distance = drag.GetDistanceFromInitialRect();

		if (!detached &&distance >= detachDistance) {
			detached = true;
		}
		else if (detached &&distance <= reattachDistance) {
			detached = false;
		}
	}

	bool CanReattach()const {
		const float distance = drag.GetDistanceFromInitialRect();
		return distance <= reattachDistance;
	}

	void Reattach() {
		drag.rect = drag.initialRect;
		drag.state = DragPieceState::FREE;
		detached = false;
	}
};

struct savePoint {
	Rectangle rect;
	bool issaved;//セーブ済みか
	Vector2 savePos;
};

// トゲ描画関数（宣言）
void DrawSpikes(Rectangle h, float spikeW);

