/* =============================================================================================== */
/* 중계서버 DDL Script                                                                             */
/*                                                                                                 */
/* 작성일 : 2021년 02월 22일                                                                       */
/* 작성자 : 홍승재                                                                                 */
/* 수정일 : 2021년 02월 22일                                                                       */
/* 수정자 : 홍승재                                                                                 */
/* =============================================================================================== */

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_REL_TRAN_CONF_M 중계서버_환경_기본                                                    */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_REL_TRAN_CONF_M
(
    REL_TRAN_INTT_CD       VARCHAR2(3         )   NOT NULL            /* 연계거래기관코드          */
  , REL_TRAN_ALWN_SEC_VL   NUMBER  (5         )   NOT NULL            /* 연계거래허용초값          */
  , SYS_LAST_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID        VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_REL_TRAN_CONF_M_PK
    ON TB_ATPASS_REL_TRAN_CONF_M (REL_TRAN_INTT_CD) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_REL_TRAN_CONF_M 
--  ADD CONSTRAINT IDX_ATPASS_REL_TRAN_CONF_M_PK PRIMARY KEY (REL_TRAN_INTT_CD);

COMMENT ON TABLE   TB_ATPASS_REL_TRAN_CONF_M                           IS '중계서버_환경_기본';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_CONF_M.REL_TRAN_INTT_CD          IS '연계거래기관코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_CONF_M.REL_TRAN_ALWN_SEC_VL      IS '연계거래허용초값';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_CONF_M.SYS_LAST_MOD_TS           IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_CONF_M.SYS_LAST_MOD_ID           IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_REL_TRAN_M 중계서버_거래_기본                                                         */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_REL_TRAN_M
(
    REL_TRAN_NO            VARCHAR2(20        )   NOT NULL            /* 연계거래번호              */
  , REL_TRAN_EASY_NO       VARCHAR2(10        )   NOT NULL            /* 연계거래간편번호          */
  , REL_TRAN_REQ_TS        VARCHAR2(17        )   NOT NULL            /* 연계거래요청일시          */
  , REL_TRAN_DCD           VARCHAR2(2         )   NOT NULL            /* 연계거래구분코드          */
  , REL_TRAN_STTS_DCD      VARCHAR2(2         )   NOT NULL            /* 연계거래상태구분코드      */
  , REL_TRAN_DTL_DCD       VARCHAR2(3         )                       /* 연계거래상세구분코드      */
  , RQST_CHNL_DCD          VARCHAR2(20        )                       /* 요청채널구분코드          */
  , APP_ID                 VARCHAR2(20        )                       /* 앱ID                      */
  , CUST_NO                VARCHAR2(20        )                       /* 고객번호                  */
  , CERT_SEQ_NO            VARCHAR2(12        )                       /* 인증서일련번호            */
  , USR_CCTN_MCTL_ID       VARCHAR2(200       )                       /* 이용자접속기기ID          */
  , CPRS_PUB_KEY           VARCHAR2(1024      )                       /* 축약서명공개키            */
  , AUTH_TRAN_NO           VARCHAR2(20        )                       /* 인증거래번호              */
  , RANDOM_KEY             VARCHAR2(128       )                       /* 전자서명원문복호화키      */
  , TRAN_ELSG_ONTT_CON     VARCHAR2(2000      )                       /* 전자서명원문내용          */
  , TRAN_ELSG_DATA_CON     VARCHAR2(8192      )                       /* 전자서명데이터내용        */
  , CRTC_PTRN_DCD          VARCHAR2(2         )                       /* 인증유형구분코드          */
  , BIO_CRTC_DCD           VARCHAR2(2         )                       /* BIO인증구분코드           */
  , BIO_CRTC_SUCC_YN       VARCHAR2(1         )                       /* BIO인증성공여부           */
  , LAST_ERR_CD            VARCHAR2(6         )                       /* 가장최근에러코드          */
  , LAST_ERR_TS            VARCHAR2(17        )                       /* 가장최근에러일시          */
  , AUTH_TRAN_NO_REG_TS    VARCHAR2(17        )                       /* 인증거래번호등록일시      */
  , REL_TRAN_ELSG_REG_TS   VARCHAR2(17        )                       /* 연계거래전자서명등록일시  */
  , REL_TRAN_VRFC_REQ_TS   VARCHAR2(17        )                       /* 연계거래전자서명검증요청일시 */
  , REL_TRAN_EXPY_TS       VARCHAR2(17        )                       /* 연계거래만료일시          */
  , REL_TRAN_EXPY_RSN_DCD  VARCHAR2(2         )                       /* 연계거래만료사유구분코드  */
  , SYS_LAST_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID        VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_REL_TRAN_M_PK
    ON TB_ATPASS_REL_TRAN_M (REL_TRAN_NO, REL_TRAN_EASY_NO, REL_TRAN_REQ_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_REL_TRAN_M 
--  ADD CONSTRAINT IDX_ATPASS_REL_TRAN_M_PK PRIMARY KEY (REL_TRAN_NO, REL_TRAN_EASY_NO, REL_TRAN_REQ_TS);
CREATE INDEX IDX_ATPASS_REL_TRAN_M_01
    ON TB_ATPASS_REL_TRAN_M (REL_TRAN_EASY_NO, REL_TRAN_NO) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_REL_TRAN_M_02
    ON TB_ATPASS_REL_TRAN_M (REL_TRAN_STTS_DCD, REL_TRAN_NO, REL_TRAN_EASY_NO) TABLESPACE TS_HFCA_I01;


COMMENT ON TABLE   TB_ATPASS_REL_TRAN_M                           IS '중계서버_거래_기본';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.REL_TRAN_NO               IS '연계거래번호';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.REL_TRAN_EASY_NO          IS '연계거래간편번호';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.REL_TRAN_REQ_TS           IS '연계거래요청일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.REL_TRAN_DCD              IS '연계거래구분코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.REL_TRAN_STTS_DCD         IS '연계거래상태구분코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.REL_TRAN_DTL_DCD          IS '연계거래상세구분코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.RQST_CHNL_DCD             IS '요청채널구분코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.APP_ID                    IS '앱ID';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.CUST_NO                   IS '고객번호';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.CERT_SEQ_NO               IS '인증서일련번호';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.USR_CCTN_MCTL_ID          IS '이용자접속기기ID';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.CPRS_PUB_KEY              IS '축약서명공개키';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.AUTH_TRAN_NO              IS '인증거래번호';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.RANDOM_KEY                IS '전자서명원문복호화키';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.TRAN_ELSG_ONTT_CON        IS '전자서명원문내용';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.TRAN_ELSG_DATA_CON        IS '전자서명데이터내용';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.CRTC_PTRN_DCD             IS '인증유형구분코드(10:PIN, 20:BIO, 30:PTN)';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.BIO_CRTC_DCD              IS 'BIO인증구분코드(00:사용안함, 01:지문, 02:FaceID)';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.BIO_CRTC_SUCC_YN          IS 'BIO인증성공여부';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.LAST_ERR_CD               IS '가장최근에러코드';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.LAST_ERR_TS               IS '가장최근에러일시';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.AUTH_TRAN_NO_REG_TS       IS '인증거래번호등록일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.REL_TRAN_ELSG_REG_TS      IS '연계거래전자서명등록일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.REL_TRAN_VRFC_REQ_TS      IS '연계거래전자서명검증요청일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.REL_TRAN_EXPY_TS          IS '연계거래만료일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.REL_TRAN_EXPY_RSN_DCD     IS '연계거래만료사유구분코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.SYS_LAST_MOD_TS           IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_M.SYS_LAST_MOD_ID           IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_REL_TRAN_H 중계서버_거래_이력                                                         */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_REL_TRAN_H
(
    REL_TRAN_NO            VARCHAR2(20        )   NOT NULL            /* 연계거래번호              */
  , REL_TRAN_EASY_NO       VARCHAR2(10        )   NOT NULL            /* 연계거래간편번호          */
  , REL_TRAN_REQ_TS        VARCHAR2(17        )   NOT NULL            /* 연계거래요청일시          */
  , REL_TRAN_REG_TS        VARCHAR2(17        )   NOT NULL            /* 최초등록일시              */
  , REL_TRAN_DCD           VARCHAR2(2         )   NOT NULL            /* 연계거래구분코드          */
  , REL_TRAN_STTS_DCD      VARCHAR2(2         )   NOT NULL            /* 연계거래상태구분코드      */
  , REL_TRAN_DTL_DCD       VARCHAR2(3         )                       /* 연계거래상세구분코드      */
  , RQST_CHNL_DCD          VARCHAR2(20        )                       /* 요청채널구분코드          */
  , APP_ID                 VARCHAR2(20        )                       /* 앱ID                      */
  , CUST_NO                VARCHAR2(20        )                       /* 고객번호                  */
  , CERT_SEQ_NO            VARCHAR2(12        )                       /* 인증서일련번호            */
  , USR_CCTN_MCTL_ID       VARCHAR2(200       )                       /* 이용자접속기기ID          */
  , CPRS_PUB_KEY           VARCHAR2(1024      )                       /* 축약서명공개키            */
  , AUTH_TRAN_NO           VARCHAR2(20        )                       /* 인증거래번호              */
  , RANDOM_KEY             VARCHAR2(128       )                       /* 전자서명원문복호화키      */
  , TRAN_ELSG_ONTT_CON     VARCHAR2(2000      )                       /* 전자서명원문내용          */
  , TRAN_ELSG_DATA_CON     VARCHAR2(8192      )                       /* 전자서명데이터내용        */
  , CRTC_PTRN_DCD          VARCHAR2(2         )                       /* 인증유형구분코드          */
  , BIO_CRTC_DCD           VARCHAR2(2         )                       /* BIO인증구분코드           */
  , BIO_CRTC_SUCC_YN       VARCHAR2(1         )                       /* BIO인증성공여부           */
  , LAST_ERR_CD            VARCHAR2(6         )                       /* 가장최근에러코드          */
  , LAST_ERR_TS            VARCHAR2(17        )                       /* 가장최근에러일시          */
  , AUTH_TRAN_NO_REG_TS    VARCHAR2(17        )                       /* 인증거래번호등록일시      */
  , REL_TRAN_ELSG_REG_TS   VARCHAR2(17        )                       /* 연계거래전자서명등록일시  */
  , REL_TRAN_VRFC_REQ_TS   VARCHAR2(17        )                       /* 연계거래전자서명검증요청일시 */
  , REL_TRAN_EXPY_TS       VARCHAR2(17        )                       /* 연계거래만료일시          */
  , REL_TRAN_EXPY_RSN_DCD  VARCHAR2(2         )                       /* 연계거래만료사유구분코드  */
  , SYS_LAST_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID        VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_REL_TRAN_H_PK
    ON TB_ATPASS_REL_TRAN_H (REL_TRAN_NO, REL_TRAN_EASY_NO, REL_TRAN_REQ_TS, REL_TRAN_REG_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_REL_TRAN_H 
--  ADD CONSTRAINT IDX_ATPASS_REL_TRAN_H_PK PRIMARY KEY (REL_TRAN_NO, REL_TRAN_EASY_NO, REL_TRAN_REQ_TS, REL_TRAN_REG_TS);
CREATE INDEX IDX_ATPASS_REL_TRAN_H_01
    ON TB_ATPASS_REL_TRAN_H (REL_TRAN_EASY_NO, REL_TRAN_NO, REL_TRAN_REG_TS) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_REL_TRAN_H_02
    ON TB_ATPASS_REL_TRAN_H (REL_TRAN_STTS_DCD, REL_TRAN_NO, REL_TRAN_EASY_NO, REL_TRAN_REG_TS) TABLESPACE TS_HFCA_I01;
/* 관리자 페이지용 인덱스 추가할 것 */
    
COMMENT ON TABLE   TB_ATPASS_REL_TRAN_H                           IS '중계서버_거래_이력';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_NO               IS '연계거래번호';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_EASY_NO          IS '연계거래간편번호';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_REG_TS           IS '최초등록일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_REQ_TS           IS '연계거래요청일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_DCD              IS '연계거래구분코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_STTS_DCD         IS '연계거래상태구분코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_DTL_DCD          IS '연계거래상세구분코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.RQST_CHNL_DCD             IS '요청채널구분코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.APP_ID                    IS '앱ID';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.CUST_NO                   IS '고객번호';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.CERT_SEQ_NO               IS '인증서일련번호';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.USR_CCTN_MCTL_ID          IS '이용자접속기기ID';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.CPRS_PUB_KEY              IS '축약서명공개키';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.AUTH_TRAN_NO              IS '인증거래번호';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.RANDOM_KEY                IS '전자서명원문복호화키';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.TRAN_ELSG_ONTT_CON        IS '전자서명원문내용';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.TRAN_ELSG_DATA_CON        IS '전자서명데이터내용';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.CRTC_PTRN_DCD             IS '인증유형구분코드(10:PIN, 20:BIO, 30:PTN)';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.BIO_CRTC_DCD              IS 'BIO인증구분코드(00:사용안함, 01:지문, 02:FaceID)';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.BIO_CRTC_SUCC_YN          IS 'BIO인증성공여부';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.LAST_ERR_CD               IS '가장최근에러코드';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.LAST_ERR_TS               IS '가장최근에러일시';
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.AUTH_TRAN_NO_REG_TS       IS '인증거래번호등록일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_ELSG_REG_TS      IS '연계거래전자서명등록일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_VRFC_REQ_TS      IS '연계거래전자서명검증요청일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_EXPY_TS          IS '연계거래만료일시';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.REL_TRAN_EXPY_RSN_DCD     IS '연계거래만료사유구분코드';       
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.SYS_LAST_MOD_TS           IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_REL_TRAN_H.SYS_LAST_MOD_ID           IS '시스템최종변경ID';

