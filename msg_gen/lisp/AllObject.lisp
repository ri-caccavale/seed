; Auto-generated. Do not edit!


(cl:in-package roseed-msg)


;//! \htmlinclude AllObject.msg.html

(cl:defclass <AllObject> (roslisp-msg-protocol:ros-message)
  ((arrayObj
    :reader arrayObj
    :initarg :arrayObj
    :type (cl:vector roseed-msg:Object)
   :initform (cl:make-array 10 :element-type 'roseed-msg:Object :initial-element (cl:make-instance 'roseed-msg:Object)))
   (size
    :reader size
    :initarg :size
    :type cl:integer
    :initform 0))
)

(cl:defclass AllObject (<AllObject>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <AllObject>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'AllObject)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name roseed-msg:<AllObject> is deprecated: use roseed-msg:AllObject instead.")))

(cl:ensure-generic-function 'arrayObj-val :lambda-list '(m))
(cl:defmethod arrayObj-val ((m <AllObject>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader roseed-msg:arrayObj-val is deprecated.  Use roseed-msg:arrayObj instead.")
  (arrayObj m))

(cl:ensure-generic-function 'size-val :lambda-list '(m))
(cl:defmethod size-val ((m <AllObject>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader roseed-msg:size-val is deprecated.  Use roseed-msg:size instead.")
  (size m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <AllObject>) ostream)
  "Serializes a message object of type '<AllObject>"
  (cl:map cl:nil #'(cl:lambda (ele) (roslisp-msg-protocol:serialize ele ostream))
   (cl:slot-value msg 'arrayObj))
  (cl:let* ((signed (cl:slot-value msg 'size)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 4294967296) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) unsigned) ostream)
    )
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <AllObject>) istream)
  "Deserializes a message object of type '<AllObject>"
  (cl:setf (cl:slot-value msg 'arrayObj) (cl:make-array 10))
  (cl:let ((vals (cl:slot-value msg 'arrayObj)))
    (cl:dotimes (i 10)
    (cl:setf (cl:aref vals i) (cl:make-instance 'roseed-msg:Object))
  (roslisp-msg-protocol:deserialize (cl:aref vals i) istream)))
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'size) (cl:if (cl:< unsigned 2147483648) unsigned (cl:- unsigned 4294967296))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<AllObject>)))
  "Returns string type for a message object of type '<AllObject>"
  "roseed/AllObject")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'AllObject)))
  "Returns string type for a message object of type 'AllObject"
  "roseed/AllObject")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<AllObject>)))
  "Returns md5sum for a message object of type '<AllObject>"
  "e85484a14b55b8e085033ea3ce2f4e0f")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'AllObject)))
  "Returns md5sum for a message object of type 'AllObject"
  "e85484a14b55b8e085033ea3ce2f4e0f")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<AllObject>)))
  "Returns full string definition for message of type '<AllObject>"
  (cl:format cl:nil "Object[10] arrayObj~%int32 size~%~%================================================================================~%MSG: roseed/Object~%float32 x~%float32 y~%float32 z~%string objName~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'AllObject)))
  "Returns full string definition for message of type 'AllObject"
  (cl:format cl:nil "Object[10] arrayObj~%int32 size~%~%================================================================================~%MSG: roseed/Object~%float32 x~%float32 y~%float32 z~%string objName~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <AllObject>))
  (cl:+ 0
     0 (cl:reduce #'cl:+ (cl:slot-value msg 'arrayObj) :key #'(cl:lambda (ele) (cl:declare (cl:ignorable ele)) (cl:+ (roslisp-msg-protocol:serialization-length ele))))
     4
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <AllObject>))
  "Converts a ROS message object to a list"
  (cl:list 'AllObject
    (cl:cons ':arrayObj (arrayObj msg))
    (cl:cons ':size (size msg))
))
