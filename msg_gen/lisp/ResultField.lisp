; Auto-generated. Do not edit!


(cl:in-package roseed-msg)


;//! \htmlinclude ResultField.msg.html

(cl:defclass <ResultField> (roslisp-msg-protocol:ros-message)
  ((numClass
    :reader numClass
    :initarg :numClass
    :type cl:string
    :initform "")
   (probability
    :reader probability
    :initarg :probability
    :type cl:float
    :initform 0.0))
)

(cl:defclass ResultField (<ResultField>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <ResultField>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'ResultField)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name roseed-msg:<ResultField> is deprecated: use roseed-msg:ResultField instead.")))

(cl:ensure-generic-function 'numClass-val :lambda-list '(m))
(cl:defmethod numClass-val ((m <ResultField>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader roseed-msg:numClass-val is deprecated.  Use roseed-msg:numClass instead.")
  (numClass m))

(cl:ensure-generic-function 'probability-val :lambda-list '(m))
(cl:defmethod probability-val ((m <ResultField>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader roseed-msg:probability-val is deprecated.  Use roseed-msg:probability instead.")
  (probability m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <ResultField>) ostream)
  "Serializes a message object of type '<ResultField>"
  (cl:let ((__ros_str_len (cl:length (cl:slot-value msg 'numClass))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_str_len) ostream))
  (cl:map cl:nil #'(cl:lambda (c) (cl:write-byte (cl:char-code c) ostream)) (cl:slot-value msg 'numClass))
  (cl:let ((bits (roslisp-utils:encode-double-float-bits (cl:slot-value msg 'probability))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <ResultField>) istream)
  "Deserializes a message object of type '<ResultField>"
    (cl:let ((__ros_str_len 0))
      (cl:setf (cl:ldb (cl:byte 8 0) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'numClass) (cl:make-string __ros_str_len))
      (cl:dotimes (__ros_str_idx __ros_str_len msg)
        (cl:setf (cl:char (cl:slot-value msg 'numClass) __ros_str_idx) (cl:code-char (cl:read-byte istream)))))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'probability) (roslisp-utils:decode-double-float-bits bits)))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<ResultField>)))
  "Returns string type for a message object of type '<ResultField>"
  "roseed/ResultField")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'ResultField)))
  "Returns string type for a message object of type 'ResultField"
  "roseed/ResultField")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<ResultField>)))
  "Returns md5sum for a message object of type '<ResultField>"
  "39910fdd5dab0e7b6b70f3b509c07be1")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'ResultField)))
  "Returns md5sum for a message object of type 'ResultField"
  "39910fdd5dab0e7b6b70f3b509c07be1")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<ResultField>)))
  "Returns full string definition for message of type '<ResultField>"
  (cl:format cl:nil "#Classe con rispettiva probabilità~%string numClass~%float64 probability~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'ResultField)))
  "Returns full string definition for message of type 'ResultField"
  (cl:format cl:nil "#Classe con rispettiva probabilità~%string numClass~%float64 probability~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <ResultField>))
  (cl:+ 0
     4 (cl:length (cl:slot-value msg 'numClass))
     8
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <ResultField>))
  "Converts a ROS message object to a list"
  (cl:list 'ResultField
    (cl:cons ':numClass (numClass msg))
    (cl:cons ':probability (probability msg))
))
