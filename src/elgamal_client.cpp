//
// Created by admin on 2026/3/9.
//
#include "rclcpp/rclcpp.hpp"
#include "rm_server/srv/el_gamal_encrypt.hpp"
#include "rm_server/msg/get_el_gamal_params.hpp"
#include "std_msgs/msg/int64.hpp"
#include <ctime>
#include <random>
#include "culculate.h"

using GetParams = rm_server::msg::GetElGamalParams;
using Encrypt = rm_server::srv::ElGamalEncrypt;
using namespace std::chrono_literals;

uint8_t step = 0;

class ElGamalClient : public rclcpp::Node {
public:
  ElGamalClient() : Node("el_gamal_client"){}
private:
};
private:
  rclcpp::Subscription<GetParams>::SharedPtr params_sub_;  //接收参数
  rclcpp::Client<Encrypt>::SharedPtr encrypt_client_;      //请求密文
  rclcpp::Publisher<std_msgs::msg::Int64>::SharedPtr result_pub_;  //发布结果
  uint64_t p_;    // 大素数
  uint64_t n_;    // 私钥
  uint64_t b_;    // 公钥

ElGamalClient() : Node("elgamal_client") {

  result_pub_ = this->create_publisher<std_msgs::msg::Int64>("/elgamal_result", 10);
  encrypt_client_ = this->create_client<Encrypt>("/elgamal_service");
  params_sub_ = this->create_subscription<GetParams>(
      "/elgamal_params",
      10,
      [&](const GetParams::SharedPtr params) -> void {
      }
  );
}

[&](const GetParams::SharedPtr params) -> void {
  if (step == 0) {
    p_ = params->p;
    uint64_t a = params->a;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint64_t> dist(1, p_ - 2);
    n_ = dist(gen);
    b_ = MonPow(a, n_, p_);
    step = 1;
  }

  if (step == 1) {
    while (!this->encrypt_client_->wait_for_service(1s)) {
      if (!rclcpp::ok()) {
        RCLCPP_ERROR(this->get_logger(), "等待服务时程序异常退出");
        return;
      }
      RCLCPP_INFO(this->get_logger(), "等待服务端上线...");
    }
    auto request = std::make_shared<Encrypt::Request>();
    request->public_key = b_;

    this->encrypt_client_->async_send_request(
        request,
        [&](rclcpp::Client<Encrypt>::SharedFuture result_future) -> void {
            auto response = result_future.get();
            uint64_t y1 = response->y1;
            uint64_t y2 = response->y2;
            uint64_t plain_text = GetResult(y1, y2, n_, p_);
            std_msgs::msg::Int64 msg;
            msg.data = plain_text;
            result_pub_->publish(msg);
            step = 0;
        }
    );
  }
}

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<ElGamalClient>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}