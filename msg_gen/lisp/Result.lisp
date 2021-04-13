; Auto-generated. Do not edit!


(cl:in-package roseed-msg)


;//! \htmlinclude Result.msg.html

(cl:defclass <Result> (roslisp-msg-protocol:ros-message)
  ((resultData
    :reader resultData
    :initarg :resultData
    :type (cl:vector roseed-msg:ResultField)
   :initform (cl:make-array 10 :element-type 'roseed-msg:ResultField :initial-element (cl:make-instance 'roseed-msg:ResultField))))
)

(cl:defclass Result (<Result>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <Result>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'Result)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name roseed-msg:<Result> is deprecated: use roseed-msg:Result instead.")))

(cl:ensure-generic-function 'resultData-val :lambda-list '(m))
(cl:defmethod resultData-val ((m <Result>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader roseed-msg:resultData-val is deprecated.  Use roseed-msg:resultData instead.")
  (resultData m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <Result>) ostream)
  "Serializes a message object of type '<Result>"
  (cl:map cl:nil #'(cl:lambda (ele) (roslisp-msg-protocol:serialize ele ostream))
   (cl:slot-value msg 'resultData))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <Result>) istream)
  "Deserializes a message object of type '<Result>"
  (cl:setf (cl:slot-value msg 'resultData) (cl:make-array 10))
  (cl:let ((vals (cl:slot-value msg 'resultData)))
    (cl:dotimes (i 10)
    (cl:setf (cl:aref vals i) (cl:make-instance 'roseed-msg:ResultField))
  (roslisp-msg-protocol:deserialize (cl:aref vals i) istream)))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<Result>)))
  "Returns string type for a message object of type '<Result>"
  "roseed/Result")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'Result)))
  "Returns string type for a message object of type 'Result"
  "roseed/Result")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<Result>)))
  "Returns md5sum for a message object of type '<Result>"
  "10d84658b9e89b74401488adeaecfd8c")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'Result)))
  "Returns md5sum for a message object of type 'Result"
  "10d84658b9e89b74401488adeaecfd8c")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<Result>)))
  "Returns full string definition for message of type '<Result>"
  (cl:format cl:nil "# I tre risultati con probabilità più alta~%ResultField[10] resultData~%~%================================================================================~%MSG: roseed/ResultField~%#Classe con rispettiva probabilità~%string numClass~%float64 probability~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'Result)))
  "Returns full string definition for message of type 'Result"
  (cl:format cl:nil "# I tre risultati con probabilità più alta~%ResultField[10] resultData~%~%================================================================================~%MSG: roseed/ResultField~%#Classe con rispettiva probabilità~%string numClass~%float64 probability~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <Result>))
  (cl:+ 0
     0 (cl:reduce #'cl:+ (cl:slot-value msg 'resultData) :key #'(cl:lambda (ele) (cl:declare (cl:ignorable ele)) (cl:+ (roslisp-msg-protocol:serialization-length ele))))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <Result>))
  "Converts a ROS message object to a list"
  (cl:list 'Result
    (cl:cons ':resultData (resultData msg))
))
