#include <ros/ros.h>
#include <image_transport/image_transport.h>
#include <opencv2/highgui.hpp>
#include <cv_bridge/cv_bridge.h>
#include <sstream>

int main(int argc, char** argv)
{
  // Check if video sources have been passed as parameters
  if (argc < 3) {
    ROS_ERROR("Usage: %s <video_source1> <video_source2>", argv[0]);
    return 1;
  }

  ros::init(argc, argv, "image_publisher", ros::init_options::AnonymousName);
  ros::NodeHandle nh;
  image_transport::ImageTransport it(nh);
  image_transport::Publisher pub1 = it.advertise("video_frame1/image", 1);
  image_transport::Publisher pub2 = it.advertise("video_frame2/image", 1);

  // Convert the passed as command line parameters index for the video devices to integers
  std::istringstream video_sourceCmd1(argv[1]);
  std::istringstream video_sourceCmd2(argv[2]);
  int video_source1, video_source2;

  // Check if they are indeed numbers
  if (!(video_sourceCmd1 >> video_source1) || !(video_sourceCmd2 >> video_source2)) {
    ROS_ERROR("Invalid video source arguments");
    return 1;
  }

  cv::VideoCapture cap1(video_source1);
  cv::VideoCapture cap2(video_source2);

  cap1.set(cv::CAP_PROP_FRAME_WIDTH, 640);
  cap1.set(cv::CAP_PROP_FRAME_HEIGHT, 360);

  cap2.set(cv::CAP_PROP_FRAME_WIDTH, 640);
  cap2.set(cv::CAP_PROP_FRAME_HEIGHT, 360);

  // Check if video devices can be opened with the given indices
  if (!cap1.isOpened() || !cap2.isOpened()) {
    ROS_ERROR("Error opening video sources");
    return 1;
  }

  cv::Mat frame1, frame2;
  sensor_msgs::ImagePtr msg1, msg2;

  ros::Rate loop_rate(30);
  while (nh.ok()) {
    cap1 >> frame1;
    cap2 >> frame2;

    // Check if grabbed frames are actually full with some content
    if (!frame1.empty()) {
      msg1 = cv_bridge::CvImage(std_msgs::Header(), "bgr8", frame1).toImageMsg();
      pub1.publish(msg1);
    }

    if (!frame2.empty()) {
      msg2 = cv_bridge::CvImage(std_msgs::Header(), "bgr8", frame2).toImageMsg();
      pub2.publish(msg2);
    }

    ros::spinOnce();
    loop_rate.sleep();
  }

  return 0;
}
