// Adafruit Motor shield library
// copyright Adafruit Industries LLC, 2009
// this code is public domain, enjoy!
#include <PS2X_lib.h>  // Khai báo thư viện PS2X
#include <AFMotor.h>
PS2X ps2x; // Tạo đối tượng tay cầm PS2

// Định nghĩa các chân kết nối Arduino với đầu thu PS2
#define PS2_DAT  A0   // Dây DAT vào chân A0
#define PS2_CMD  A1   // Dây CMD vào chân A1
#define PS2_SEL  A2   // Dây SEL (ATT) vào chân A2
#define PS2_CLK  A3   // Dây CLK vào chân A3

enum class CarState : uint8_t { //Ép kiểu dữ liệu là uint8_t để SAVE BỘ NHỚ
  STATE_STOP = 0, 
  STATE_FORWARD,
  STATE_BACKWARD,
  STATE_TURNLEFT,
  STATE_TURNRIGHT,
};

CarState CurrentVehicleState = CarState::STATE_STOP;
int error = 0;
int speed = 200;
// DC motor on M2
AF_DCMotor motor1(1);
AF_DCMotor motor2(2);

void setup() {
  Serial.begin(9600);           // set up Serial library at 9600 bps
  // Khởi tạo tay cầm PS2: ps2x.config_gamepad(CLK, CMD, SEL, DAT, áp suất, độ rung)
  error = ps2x.config_gamepad(PS2_CLK, PS2_CMD, PS2_SEL, PS2_DAT, true, true);  
  if(error == 0){
    Serial.println("Ket noi tay cam PS2 thanh cong!");
  } else {
    Serial.println("Khong tim thay tay cam. Vui long kiem tra lai day noi!");
  } 
  Serial.println("Motor party!");
  // turn on motor #2
  motor1.setSpeed(150);
  motor2.setSpeed(150);
  motor1.run(RELEASE);
  motor2.run(RELEASE);
}

void goForward(){ // Xe đi tiến
  motor1.run(FORWARD);
  motor2.run(FORWARD);
}

void goBackward() { // Xe đi lùi
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
}

void turnRight() { // Xe quay phải
  motor2.run(FORWARD);
  motor1.run(BACKWARD);
}

void turnLeft() { //Xe quay trái
  motor2.run(BACKWARD);
  motor1.run(FORWARD);
}

void Stop() { //Xe dừng lại
  motor1.run(RELEASE);
  motor2.run(RELEASE);
}
// Test the DC motor, stepper and servo ALL AT ONCE!
void loop() {
  if(error == 1) return; // Nếu lỗi kết nối thì không chạy tiếp
  
  ps2x.read_gamepad(); // Đọc dữ liệu từ tay cầm

  int ly = ps2x.Analog(PSS_LY); // Trục Y cần Analog trái 
  int rx = ps2x.Analog(PSS_RX); // Trục X cần Analog phải
  // Kiểm tra nút bấm dạng ON/OFF
  if(ly < 60) {
    CurrentVehicleState = CarState::STATE_FORWARD;
    Serial.println("Xe di tien");
  }
  else if (ly >200) {
    CurrentVehicleState = CarState::STATE_BACKWARD;
    Serial.println("Xe di lui");
  }
  else if(rx < 60) {
    CurrentVehicleState = CarState::STATE_TURNLEFT;
    Serial.println("Xe quay trai");
  }
  else if(rx > 200) {
    CurrentVehicleState = CarState::STATE_TURNRIGHT;
    Serial.println("Xe quay phai");
  }
  else {
    CurrentVehicleState = CarState::STATE_STOP;
  }

  switch (CurrentVehicleState) {
    case CarState::STATE_FORWARD:
      goForward();
      break;
    case CarState::STATE_BACKWARD:
      goBackward();
      break;
    case CarState::STATE_TURNLEFT:
      turnLeft();
      break;
    case CarState::STATE_TURNRIGHT:
      turnRight();
      break;
    case CarState::STATE_STOP:
    default:
      Stop();
      break;
  }

  if(ps2x.Button(PSB_L1) && speed <= 250 ) {
    speed+=5;
    Serial.print("Tang toc: ");
    Serial.println(speed);
    motor1.setSpeed(speed);
    motor2.setSpeed(speed);
  }
  if(ps2x.Button(PSB_L2) && speed >= 100 ) {
    speed-=5;
    Serial.print("Giam toc:");
    Serial.println(speed);
    motor1.setSpeed(speed);
    motor2.setSpeed(speed);
  }
  delay(100); // Chờ 50ms trước khi đọc lượt tiếp theo
}
