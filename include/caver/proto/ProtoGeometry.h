#ifndef CAVER_PROTO_GEOMETRY_H
#define CAVER_PROTO_GEOMETRY_H
namespace Caver {
struct Box;
struct Circle;
struct Rectangle;
struct Vector3;
namespace Proto {
class Box;
class Circle;
class Rectangle;
class Vector3;
}
void BoxToProtobufMessage(const Box& value, Proto::Box* message);
void CircleToProtobufMessage(const Circle& value, Proto::Circle* message);
void RectangleToProtobufMessage(const Rectangle& value, Proto::Rectangle* message);
void Vector3ToProtobufMessage(const Vector3& value, Proto::Vector3* message);
}
#endif
