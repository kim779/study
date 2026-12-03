/* =============================================================================================== */
/* IBK투자증권 DDL Script                                                                         */
/*                                                                                                 */
/* 작성일 : 2019년 10월 19일                                                                       */
/* 작성자 : 김태희                                                                                 */
/* 수정일 : 2019년 11월 20일                                                                       */
/* 수정자 : 홍승재                                                                                 */
/* =============================================================================================== */

/* ----------------------------------------------------------------------------------------------- */
/* 전체 환경설정 관련의 건                                                                         */
/* ----------------------------------------------------------------------------------------------- */
/* 가. 임시저장 기능을 제공해야 한다. (관리자별)                                                   */
/* 나. 인증서 및 OTP는 APP별로 별도 관리가 가능해야 한다.                                          */
/* ----------------------------------------------------------------------------------------------- */

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CONF_M 모바일인증서환경기본                                                           */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CONF_M
(
    ISNC_INTT_CD           VARCHAR2(3         )   NOT NULL            /* 발급기관코드              */
  , ISNC_INTT_NM           VARCHAR2(50        )                       /* 발급기관명                */
  , CERT_VNDR_CD           VARCHAR2(3         )   NOT NULL            /* 인증서 벤더코드           */
  , OTP_INTT_CD            VARCHAR2(5         )   NOT NULL            /* OTP 기관코드              */
  , OTP_VNDR_CD            VARCHAR2(3         )   NOT NULL            /* OTP 벤더코드              */
  , CERT_EXPY_TRM_STUP_MM_VL NUMBER(5         )   NOT NULL            /* 인증서만료기간설정월값    */
  , CERT_EXPY_TRM_GDNC_MM_VL NUMBER(5         )   NOT NULL            /* 인증서만료기간안내월값    */
  , OTP_EXPY_TRM_STUP_MM_VL  NUMBER(5         )   NOT NULL            /* OTP만료기간설정월값       */
  , OTP_EXPY_TRM_GDNC_MM_VL  NUMBER(5         )   NOT NULL            /* OTP만료기간안내월값       */
  , OTP_CYCLE_SEC_VL       NUMBER  (3         )   NOT NULL            /* OTP순환초값               */
  , TRAN_ALWN_SEC_VL       NUMBER  (5         )   NOT NULL            /* 거래허용초값              */  
  , OTP_MXMM_EROR_ALWN_CNT NUMBER  (3         )   NOT NULL            /* OTP최대오류허용건수       */  
  , CERT_MULTI_MDA_SUPP_YN VARCHAR2(1         )   NOT NULL            /* 인증서다매체지원여부      */  
  , SYS_LAST_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID        VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CONF_M_PK
    ON TB_ATPASS_CONF_M (ISNC_INTT_CD) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CONF_M 
--      ADD CONSTRAINT IDX_ATPASS_CONF_M_PK PRIMARY KEY (ISNC_INTT_CD) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_CONF_M                           IS '모바일인증서환경기본';
COMMENT ON COLUMN  TB_ATPASS_CONF_M.ISNC_INTT_CD              IS '발급기관코드';       
COMMENT ON COLUMN  TB_ATPASS_CONF_M.ISNC_INTT_NM              IS '발급기관명';         
COMMENT ON COLUMN  TB_ATPASS_CONF_M.CERT_VNDR_CD              IS '인증서 벤더코드';    
COMMENT ON COLUMN  TB_ATPASS_CONF_M.OTP_INTT_CD               IS 'OTP 기관코드';       
COMMENT ON COLUMN  TB_ATPASS_CONF_M.OTP_VNDR_CD               IS 'OTP 벤더코드';       
COMMENT ON COLUMN  TB_ATPASS_CONF_M.CERT_EXPY_TRM_STUP_MM_VL  IS '인증서만료기간설정월값';  
COMMENT ON COLUMN  TB_ATPASS_CONF_M.CERT_EXPY_TRM_GDNC_MM_VL  IS '인증서만료기간안내월값';   
COMMENT ON COLUMN  TB_ATPASS_CONF_M.OTP_EXPY_TRM_STUP_MM_VL   IS 'OTP만료기간설정월값';  
COMMENT ON COLUMN  TB_ATPASS_CONF_M.OTP_EXPY_TRM_GDNC_MM_VL   IS 'OTP만료기간안내월값';   
COMMENT ON COLUMN  TB_ATPASS_CONF_M.OTP_CYCLE_SEC_VL          IS 'OTP순환초값';        
COMMENT ON COLUMN  TB_ATPASS_CONF_M.TRAN_ALWN_SEC_VL          IS '거래허용초값';       
COMMENT ON COLUMN  TB_ATPASS_CONF_M.OTP_MXMM_EROR_ALWN_CNT    IS 'OTP최대오류허용건수';
COMMENT ON COLUMN  TB_ATPASS_CONF_M.CERT_MULTI_MDA_SUPP_YN    IS '인증서다매체지원여부'; 
COMMENT ON COLUMN  TB_ATPASS_CONF_M.SYS_LAST_MOD_TS           IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_CONF_M.SYS_LAST_MOD_ID           IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CONF_H 모바일인증서환경이력                                                           */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CONF_H
(
    ISNC_INTT_CD           VARCHAR2(3         )   NOT NULL            /* 발급기관코드              */
  , CONF_MOD_TS            VARCHAR2(17        )   NOT NULL            /* 환경변경일시              */
  , ISNC_INTT_NM           VARCHAR2(50        )                       /* 발급기관명                */
  , CERT_VNDR_CD           VARCHAR2(3         )   NOT NULL            /* 인증서 벤더코드           */
  , OTP_INTT_CD            VARCHAR2(5         )   NOT NULL            /* OTP 기관코드              */
  , OTP_VNDR_CD            VARCHAR2(3         )   NOT NULL            /* OTP 벤더코드              */
  , CERT_EXPY_TRM_STUP_MM_VL NUMBER(5         )   NOT NULL            /* 인증서만료기간설정월값    */
  , CERT_EXPY_TRM_GDNC_MM_VL NUMBER(5         )   NOT NULL            /* 인증서만료기간안내월값    */
  , OTP_EXPY_TRM_STUP_MM_VL  NUMBER(5         )   NOT NULL            /* OTP만료기간설정월값       */
  , OTP_EXPY_TRM_GDNC_MM_VL  NUMBER(5         )   NOT NULL            /* OTP만료기간안내월값       */
  , OTP_CYCLE_SEC_VL       NUMBER  (3         )   NOT NULL            /* OTP순환초값               */
  , TRAN_ALWN_SEC_VL       NUMBER  (5         )   NOT NULL            /* 거래허용초값              */  
  , OTP_MXMM_EROR_ALWN_CNT NUMBER  (3         )   NOT NULL            /* OTP최대오류허용건수       */  
  , CERT_MULTI_MDA_SUPP_YN VARCHAR2(1         )   NOT NULL            /* 인증서다매체지원여부      */  
  , SYS_LAST_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID        VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CONF_H_PK
    ON TB_ATPASS_CONF_H (ISNC_INTT_CD, CONF_MOD_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CONF_H 
--      ADD CONSTRAINT IDX_ATPASS_CONF_H_PK PRIMARY KEY (ISNC_INTT_CD, CONF_MOD_TS) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_CONF_H                           IS '모바일인증서환경이력';
COMMENT ON COLUMN  TB_ATPASS_CONF_H.ISNC_INTT_CD              IS '발급기관코드';       
COMMENT ON COLUMN  TB_ATPASS_CONF_H.CONF_MOD_TS               IS '환경변경일시';
COMMENT ON COLUMN  TB_ATPASS_CONF_H.ISNC_INTT_NM              IS '발급기관명';         
COMMENT ON COLUMN  TB_ATPASS_CONF_H.CERT_VNDR_CD              IS '인증서 벤더코드';    
COMMENT ON COLUMN  TB_ATPASS_CONF_H.OTP_INTT_CD               IS 'OTP 기관코드';       
COMMENT ON COLUMN  TB_ATPASS_CONF_H.OTP_VNDR_CD               IS 'OTP 벤더코드';       
COMMENT ON COLUMN  TB_ATPASS_CONF_H.CERT_EXPY_TRM_STUP_MM_VL  IS '인증서만료기간설정월값';  
COMMENT ON COLUMN  TB_ATPASS_CONF_H.CERT_EXPY_TRM_GDNC_MM_VL  IS '인증서만료기간안내월값';   
COMMENT ON COLUMN  TB_ATPASS_CONF_H.OTP_EXPY_TRM_STUP_MM_VL   IS 'OTP만료기간설정월값';  
COMMENT ON COLUMN  TB_ATPASS_CONF_H.OTP_EXPY_TRM_GDNC_MM_VL   IS 'OTP만료기간안내월값';   
COMMENT ON COLUMN  TB_ATPASS_CONF_H.OTP_CYCLE_SEC_VL          IS 'OTP순환초값';        
COMMENT ON COLUMN  TB_ATPASS_CONF_H.TRAN_ALWN_SEC_VL          IS '거래허용초값';       
COMMENT ON COLUMN  TB_ATPASS_CONF_H.OTP_MXMM_EROR_ALWN_CNT    IS 'OTP최대오류허용건수';
COMMENT ON COLUMN  TB_ATPASS_CONF_H.CERT_MULTI_MDA_SUPP_YN    IS '인증서다매체지원여부'; 
COMMENT ON COLUMN  TB_ATPASS_CONF_H.SYS_LAST_MOD_TS           IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_CONF_H.SYS_LAST_MOD_ID           IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CONF_T 모바일인증서환경임시저장                                                       */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CONF_T
(
    CONF_TMP_ID            VARCHAR2(20        )   NOT NULL            /* 환경임시ID                */
                                                                      /* YYYYMMDDHH24MISSFF        */
  , REG_MNGR_ID            VARCHAR2(20        )   NOT NULL            /* 등록관리자ID              */
  , ISNC_INTT_CD           VARCHAR2(3         )   NOT NULL            /* 발급기관코드              */
  , ISNC_INTT_NM           VARCHAR2(50        )                       /* 발급기관명                */
  , CERT_VNDR_CD           VARCHAR2(3         )   NOT NULL            /* 인증서 벤더코드           */
  , OTP_INTT_CD            VARCHAR2(5         )   NOT NULL            /* OTP 기관코드              */
  , OTP_VNDR_CD            VARCHAR2(3         )   NOT NULL            /* OTP 벤더코드              */
  , CERT_EXPY_TRM_STUP_MM_VL NUMBER(5         )   NOT NULL            /* 인증서만료기간설정월값    */
  , CERT_EXPY_TRM_GDNC_MM_VL NUMBER(5         )   NOT NULL            /* 인증서만료기간안내월값    */
  , OTP_EXPY_TRM_STUP_MM_VL  NUMBER(5         )   NOT NULL            /* OTP만료기간설정월값       */
  , OTP_EXPY_TRM_GDNC_MM_VL  NUMBER(5         )   NOT NULL            /* OTP만료기간안내월값       */
  , OTP_CYCLE_SEC_VL       NUMBER  (3         )   NOT NULL            /* OTP순환초값               */
  , TRAN_ALWN_SEC_VL       NUMBER  (5         )   NOT NULL            /* 거래허용초값              */  
  , OTP_MXMM_EROR_ALWN_CNT NUMBER  (3         )   NOT NULL            /* OTP최대오류허용건수       */  
  , CERT_MULTI_MDA_SUPP_YN VARCHAR2(1         )   NOT NULL            /* 인증서다매체지원여부      */  
  , SYS_LAST_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID        VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CONF_T_PK
    ON TB_ATPASS_CONF_T (CONF_TMP_ID, REG_MNGR_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CONF_T 
--      ADD CONSTRAINT IDX_ATPASS_CONF_T_PK PRIMARY KEY (CONF_TMP_ID, REG_MNGR_ID) USING INDEX;

CREATE INDEX IDX_ATPASS_CONF_T_01 
      ON TB_ATPASS_CONF_T (REG_MNGR_ID, ISNC_INTT_CD) TABLESPACE TS_HFCA_I01;	  

COMMENT ON TABLE   TB_ATPASS_CONF_T                           IS '모바일인증서환경임시저장';
COMMENT ON COLUMN  TB_ATPASS_CONF_T.CONF_TMP_ID               IS '환경임시ID';       
COMMENT ON COLUMN  TB_ATPASS_CONF_T.REG_MNGR_ID               IS '등록관리자ID';
COMMENT ON COLUMN  TB_ATPASS_CONF_T.ISNC_INTT_CD              IS '발급기관코드';       
COMMENT ON COLUMN  TB_ATPASS_CONF_T.ISNC_INTT_NM              IS '발급기관명';         
COMMENT ON COLUMN  TB_ATPASS_CONF_T.CERT_VNDR_CD              IS '인증서 벤더코드';    
COMMENT ON COLUMN  TB_ATPASS_CONF_T.OTP_INTT_CD               IS 'OTP 기관코드';       
COMMENT ON COLUMN  TB_ATPASS_CONF_T.OTP_VNDR_CD               IS 'OTP 벤더코드';       
COMMENT ON COLUMN  TB_ATPASS_CONF_T.CERT_EXPY_TRM_STUP_MM_VL  IS '인증서만료기간설정월값';  
COMMENT ON COLUMN  TB_ATPASS_CONF_T.CERT_EXPY_TRM_GDNC_MM_VL  IS '인증서만료기간안내월값';   
COMMENT ON COLUMN  TB_ATPASS_CONF_T.OTP_EXPY_TRM_STUP_MM_VL   IS 'OTP만료기간설정월값';  
COMMENT ON COLUMN  TB_ATPASS_CONF_T.OTP_EXPY_TRM_GDNC_MM_VL   IS 'OTP만료기간안내월값';   
COMMENT ON COLUMN  TB_ATPASS_CONF_T.OTP_CYCLE_SEC_VL          IS 'OTP순환초값';        
COMMENT ON COLUMN  TB_ATPASS_CONF_T.TRAN_ALWN_SEC_VL          IS '거래허용초값';       
COMMENT ON COLUMN  TB_ATPASS_CONF_T.OTP_MXMM_EROR_ALWN_CNT    IS 'OTP최대오류허용건수';
COMMENT ON COLUMN  TB_ATPASS_CONF_T.CERT_MULTI_MDA_SUPP_YN    IS '인증서다매체지원여부'; 
COMMENT ON COLUMN  TB_ATPASS_CONF_T.SYS_LAST_MOD_TS           IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_CONF_T.SYS_LAST_MOD_ID           IS '시스템최종변경ID';         

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CRTC_CONF_M 모바일인증유형기본                                                        */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CRTC_CONF_M
(
    CRTC_PTRN_DCD           VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드         */ 
  , CRTC_PTRN_NM            VARCHAR2(50        )   NOT NULL            /* 인증유형명               */
  , CRTC_MAXX_EROR_ALWN_CNT NUMBER  (3         )   NOT NULL            /* 인증최대오류허용건수     */
  , CERT_DISCARD_YN         VARCHAR2(1         )   NOT NULL            /* 인증서폐기여부           */
  , CRTC_PTRN_DISUSE_YN     VARCHAR2(1         )   NOT NULL            /* 인증유형사용중지여부     */
  , CRTC_APP_SHARE_YN       VARCHAR2(1         )   NOT NULL            /* 인증유형APP공유여부      */
  , COMM_CHNL_DCD           VARCHAR2(20        )   NOT NULL            /* 공통매체구분코드         */
  , SYS_LAST_MOD_TS         VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시       */
  , SYS_LAST_MOD_ID         VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID         */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CRTC_CONF_M_PK
    ON TB_ATPASS_CRTC_CONF_M (CRTC_PTRN_DCD) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CRTC_CONF_M 
--      ADD CONSTRAINT IDX_ATPASS_CRTC_CONF_M_PK PRIMARY KEY (CRTC_PTRN_DCD) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_CRTC_CONF_M                          IS '모바일인증유형기본';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_M.CRTC_PTRN_DCD            IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_M.CRTC_PTRN_NM             IS '인증유형명';         
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_M.CRTC_MAXX_EROR_ALWN_CNT  IS '인증최대오류허용건수';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_M.CERT_DISCARD_YN          IS '인증서폐기여부';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_M.CRTC_PTRN_DISUSE_YN      IS '인증유형사용중지여부';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_M.CRTC_APP_SHARE_YN        IS '인증유형APP공유여부';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_M.COMM_CHNL_DCD            IS '공통매체구분코드';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_M.SYS_LAST_MOD_TS          IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_M.SYS_LAST_MOD_ID          IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CRTC_CONF_H 모바일인증유형이력                                                        */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CRTC_CONF_H
(
    CRTC_PTRN_DCD           VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드         */ 
  , CRTC_PTRN_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 인증유형수정일시         */
  , CRTC_PTRN_NM            VARCHAR2(50        )   NOT NULL            /* 인증유형명               */
  , CRTC_MAXX_EROR_ALWN_CNT NUMBER  (3         )   NOT NULL            /* 인증최대오류허용건수     */
  , CERT_DISCARD_YN         VARCHAR2(1         )   NOT NULL            /* 인증서폐기여부           */
  , CRTC_PTRN_DISUSE_YN     VARCHAR2(1         )   NOT NULL            /* 인증유형사용중지여부     */
  , CRTC_APP_SHARE_YN       VARCHAR2(1         )   NOT NULL            /* 인증유형APP공유여부      */
  , COMM_CHNL_DCD           VARCHAR2(20        )   NOT NULL            /* 공통매체구분코드         */
  , SYS_LAST_MOD_TS         VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시       */
  , SYS_LAST_MOD_ID         VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID         */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CRTC_CONF_H_PK
    ON TB_ATPASS_CRTC_CONF_H (CRTC_PTRN_DCD, CRTC_PTRN_MOD_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CRTC_CONF_H 
--      ADD CONSTRAINT IDX_ATPASS_CRTC_CONF_H_PK PRIMARY KEY (CRTC_PTRN_DCD, CRTC_PTRN_MOD_TS) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_CRTC_CONF_H                          IS '모바일인증유형이력';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_H.CRTC_PTRN_DCD            IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_H.CRTC_PTRN_MOD_TS         IS '인증유형수정일시';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_H.CRTC_PTRN_NM             IS '인증유형명';         
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_H.CRTC_MAXX_EROR_ALWN_CNT  IS '인증최대오류허용건수';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_H.CERT_DISCARD_YN          IS '인증서폐기여부';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_H.CRTC_PTRN_DISUSE_YN      IS '인증유형사용중지여부';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_H.CRTC_APP_SHARE_YN        IS '인증유형APP공유여부';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_H.COMM_CHNL_DCD            IS '공통매체구분코드';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_H.SYS_LAST_MOD_TS          IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_H.SYS_LAST_MOD_ID          IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CRTC_CONF_H 모바일인증유형임시저장                                                    */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CRTC_CONF_T
(
    CRTC_PTRN_TMP_ID        VARCHAR2(20        )   NOT NULL            /* 인증유형임시ID           */
                                                                       /* YYYYMMDDHH24MISSFF       */
  , REG_MNGR_ID             VARCHAR2(20        )   NOT NULL            /* 등록관리자ID             */
  , CRTC_PTRN_DCD           VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드         */ 
  , CRTC_PTRN_NM            VARCHAR2(50        )   NOT NULL            /* 인증유형명               */
  , CRTC_MAXX_EROR_ALWN_CNT NUMBER  (3         )   NOT NULL            /* 인증최대오류허용건수     */
  , CERT_DISCARD_YN         VARCHAR2(1         )   NOT NULL            /* 인증서폐기여부           */
  , CRTC_PTRN_DISUSE_YN     VARCHAR2(1         )   NOT NULL            /* 인증유형사용중지여부     */
  , CRTC_APP_SHARE_YN       VARCHAR2(1         )   NOT NULL            /* 인증유형APP공유여부      */
  , COMM_CHNL_DCD           VARCHAR2(20        )   NOT NULL            /* 공통매체구분코드         */
  , SYS_LAST_MOD_TS         VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시       */
  , SYS_LAST_MOD_ID         VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID         */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CRTC_CONF_T_PK
    ON TB_ATPASS_CRTC_CONF_T (CRTC_PTRN_TMP_ID, REG_MNGR_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CRTC_CONF_T 
--      ADD CONSTRAINT IDX_ATPASS_CRTC_CONF_T_PK PRIMARY KEY (CRTC_PTRN_TMP_ID, REG_MNGR_ID) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_CRTC_CONF_T                          IS '모바일인증유형임시저장';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.CRTC_PTRN_TMP_ID         IS '인증유형임시ID';       
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.REG_MNGR_ID              IS '등록관리자ID';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.CRTC_PTRN_DCD            IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.CRTC_PTRN_NM             IS '인증유형명';         
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.CRTC_MAXX_EROR_ALWN_CNT  IS '인증최대오류허용건수';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.CERT_DISCARD_YN          IS '인증서폐기여부';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.CRTC_PTRN_DISUSE_YN      IS '인증유형사용중지여부';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.CRTC_APP_SHARE_YN        IS '인증유형APP공유여부';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.COMM_CHNL_DCD            IS '공통매체구분코드';          
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.SYS_LAST_MOD_TS          IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CRTC_CONF_T.SYS_LAST_MOD_ID          IS '시스템최종변경ID';       


/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CERT_CRTC_M 모바일인증서인증정보기본                                                  */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CERT_CRTC_M
(
    CUST_NO                  VARCHAR2(20        )   NOT NULL            /* 고객번호                  */ 
  , CRTC_PTRN_DCD            VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */
  , RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 매체구분코드              */ 
  , USR_CCTN_MCTL_ID         VARCHAR2(200       )   NOT NULL            /* 이용자접속기기ID          */
  , CERT_DATA_CON            VARCHAR2(256       )   NOT NULL            /* 인증데이터내용            */ 
  , BIO_CRTC_DCD             VARCHAR2(2         )   NOT NULL            /* BIO인증구분코드           */
  , CRTC_EROR_CNT            NUMBER  (3         )   NOT NULL            /* 인증오류건수              */
  , CRTC_PTRN_USE_YN         VARCHAR2(1         )   NOT NULL            /* 인증유형사용여부          */
  , CRTC_PTRN_LOCK_YN        VARCHAR2(1         )   NOT NULL            /* 인증유형잠김여부          */
  , CRTC_PTRN_LAST_LOCK_TS   VARCHAR2(17        )                       /* 인증유형최종잠김일시      */
  , CRTC_PTRN_LAST_DISUSE_TS VARCHAR2(17        )                       /* 인증유형최종사용중지일시  */
  , CRTC_DATA_LAST_MOD_TS    VARCHAR2(17        )                       /* 인증데이터최종변경일시    */
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */    
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CERT_CRTC_M_PK
    ON TB_ATPASS_CERT_CRTC_M (CUST_NO, CRTC_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CERT_CRTC_M 
--      ADD CONSTRAINT IDX_ATPASS_CERT_CRTC_M_PK PRIMARY KEY (CUST_NO, CRTC_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_CERT_CRTC_M                           IS '모바일인증유형기본';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.CUST_NO                   IS '고객번호';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.CRTC_PTRN_DCD             IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.RQST_CHNL_DCD             IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.USR_CCTN_MCTL_ID          IS '이용자접속기기ID';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.CERT_DATA_CON             IS '인증데이터내용';             
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.BIO_CRTC_DCD              IS 'BIO인증구분코드';         
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.CRTC_EROR_CNT             IS '인증오류건수';            
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.CRTC_PTRN_USE_YN          IS '인증유형사용여부';        
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.CRTC_PTRN_LOCK_YN         IS '인증유형잠김여부';        
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.CRTC_PTRN_LAST_LOCK_TS    IS '인증유형최종잠김일시';    
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.CRTC_PTRN_LAST_DISUSE_TS  IS '인증유형최종사용중지일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.CRTC_DATA_LAST_MOD_TS     IS '인증데이터최종변경일시';  
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.SYS_LAST_MOD_TS           IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_M.SYS_LAST_MOD_ID           IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CERT_CRTC_H 모바일인증서인증정보이력                                                  */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CERT_CRTC_H
(
    CUST_NO                  VARCHAR2(20        )   NOT NULL            /* 고객번호                  */ 
  , CRTC_PTRN_DCD            VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */ 
  , RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 매체구분코드              */ 
  , USR_CCTN_MCTL_ID         VARCHAR2(200       )   NOT NULL            /* 이용자접속기기ID          */  
  , CRTC_PTRN_STTS_MOD_TS    VARCHAR2(17        )   NOT NULL            /* 인증유형상태변경일시      */ 
  , CERT_DATA_CON            VARCHAR2(256       )   NOT NULL            /* 인증데이터내용            */ 
  , BIO_CRTC_DCD             VARCHAR2(2         )   NOT NULL            /* BIO인증구분코드           */
  , CRTC_EROR_CNT            NUMBER  (3         )   NOT NULL            /* 인증오류건수              */
  , CRTC_PTRN_USE_YN         VARCHAR2(1         )   NOT NULL            /* 인증유형사용여부          */
  , CRTC_PTRN_LOCK_YN        VARCHAR2(1         )   NOT NULL            /* 인증유형잠김여부          */
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */    
)
TABLESPACE TS_HFCA_D01
--PARTITION BY RANGE (CRTC_PTRN_STTS_MOD_TS)
--(
--    PARTITION P_TB_ATPASS_CERT_CRTC_H_202003 VALUES LESS THAN ('20200401000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202004 VALUES LESS THAN ('20200501000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202005 VALUES LESS THAN ('20200601000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202006 VALUES LESS THAN ('20200701000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202007 VALUES LESS THAN ('20200801000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202008 VALUES LESS THAN ('20200901000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202009 VALUES LESS THAN ('20201001000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202010 VALUES LESS THAN ('20201101000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202011 VALUES LESS THAN ('20201201000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202012 VALUES LESS THAN ('20210101000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202101 VALUES LESS THAN ('20210201000000000')
--,   PARTITION P_TB_ATPASS_CERT_CRTC_H_202102 VALUES LESS THAN ('20210301000000000')
----,   PARTITION P_TB_ATPASS_CERT_CRTC_H_MAX    VALUES LESS THAN (MAXVALUE           )
--    TABLESPACE TS_HFCA_D01
--)
;

--CREATE UNIQUE INDEX IDX_ATPASS_CERT_CRTC_H_PK
--    ON TB_ATPASS_CERT_CRTC_H (CUST_NO, CRTC_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, CRTC_PTRN_STTS_MOD_TS) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE UNIQUE INDEX IDX_ATPASS_CERT_CRTC_H_PK
    ON TB_ATPASS_CERT_CRTC_H (CUST_NO, CRTC_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, CRTC_PTRN_STTS_MOD_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CERT_CRTC_H 
--      ADD CONSTRAINT IDX_ATPASS_CERT_CRTC_H_PK PRIMARY KEY (CUST_NO, CRTC_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, CRTC_PTRN_STTS_MOD_TS) USING INDEX;

--CREATE INDEX IDX_ATPASS_CERT_CRTC_H_01
--    ON TB_ATPASS_CERT_CRTC_H (CRTC_PTRN_STTS_MOD_TS, CUST_NO, CRTC_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE INDEX IDX_ATPASS_CERT_CRTC_H_01
    ON TB_ATPASS_CERT_CRTC_H (CRTC_PTRN_STTS_MOD_TS, CUST_NO, CRTC_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID) TABLESPACE TS_HFCA_I01;
	  
COMMENT ON TABLE   TB_ATPASS_CERT_CRTC_H                           IS '모바일인증서인증정보이력';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.CUST_NO                   IS '고객번호';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.CRTC_PTRN_DCD             IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.RQST_CHNL_DCD             IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.USR_CCTN_MCTL_ID          IS '이용자접속기기ID';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.CRTC_PTRN_STTS_MOD_TS     IS '인증유형상태변경일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.CERT_DATA_CON             IS '인증데이터내용';             
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.BIO_CRTC_DCD              IS 'BIO인증구분코드';         
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.CRTC_EROR_CNT             IS '인증오류건수';            
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.CRTC_PTRN_USE_YN          IS '인증유형사용여부';        
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.CRTC_PTRN_LOCK_YN         IS '인증유형잠김여부';       
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.SYS_LAST_MOD_TS           IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_H.SYS_LAST_MOD_ID           IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_APP_M APP정보기본                                                                     */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_APP_M
(
    RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 매체구분코드              */ 
  , APP_NM                   VARCHAR2(100       )   NOT NULL            /* APP명                     */
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */    
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_APP_M_PK
    ON TB_ATPASS_APP_M (RQST_CHNL_DCD) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_APP_M 
--      ADD CONSTRAINT IDX_ATPASS_APP_M_PK PRIMARY KEY (RQST_CHNL_DCD) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_APP_M                                 IS 'APP정보기본';
COMMENT ON COLUMN  TB_ATPASS_APP_M.RQST_CHNL_DCD                   IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_APP_M.APP_NM                          IS 'APP명';
COMMENT ON COLUMN  TB_ATPASS_APP_M.SYS_LAST_MOD_TS                 IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_APP_M.SYS_LAST_MOD_ID                 IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CERT_M 모바일인증서기본                                                               */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CERT_M
(
  	CERT_SEQ_NO            VARCHAR2(12        )   NOT NULL            /* 인증서일련번호            */ 
  , RQST_CHNL_DCD          VARCHAR2(20        )   NOT NULL            /* 매체구분코드              */
  , ISNC_INTT_CD           VARCHAR2(3         )   NOT NULL            /* 발급기관코드              */
  , CUST_NO                VARCHAR2(20        )   NOT NULL            /* 고객번호                  */
  , CERT_BASE_KEY          VARCHAR2(2048      )   NOT NULL            /* 인증서기본키              */
  , CERT_STTS_DCD          VARCHAR2(2         )   NOT NULL            /* 인증서상태구분코드        */
  , VLTE_STTG_YMD          VARCHAR2(8         )   NOT NULL            /* 유효기간시작일            */
  , VLTE_EXPY_YMD          VARCHAR2(8         )   NOT NULL            /* 유효기간만료일            */
  , ISNC_TS                VARCHAR2(17        )   NOT NULL            /* 발급일시                  */
  , DCRD_TS                VARCHAR2(17        )                       /* 폐기일시                  */
  , USR_CCTN_MCTL_ID       VARCHAR2(200       )   NOT NULL            /* 이용자접속기기ID          */
  , MSB_VRSN_VL            VARCHAR2(32        )   NOT NULL            /* MSB버전값                 */
  , NCFR_UNIQ_NO           VARCHAR2(32        )                       /* 비대면고유번호            */
  , PRIV_CTFC_RE_ERLM_OBJT_YN VARCHAR2(1      )                       /* 육안확인완료여부(Y/N)     */
  , PRIV_CTFC_ERLM_MTHD_CD VARCHAR2(2         )                       /* 사설인증등록방법코드      */
  , PRSF_CFRM_MTHD_CD      VARCHAR2(2         )                       /* 본인확인방법코드          */
  , NCFR_UNIQ_NO_REG_TS    VARCHAR2(17        )                       /* 비대면고유번호등록일시    */
  , NCFR_STATUS_MDFY_TS    VARCHAR2(17        )                       /* 비대면육안확인상태변경일시*/
  , SYS_LAST_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID        VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CERT_M_PK
    ON TB_ATPASS_CERT_M (CERT_SEQ_NO) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CERT_M 
--      ADD CONSTRAINT IDX_ATPASS_CERT_M_PK PRIMARY KEY (CERT_SEQ_NO) USING INDEX;
	  
CREATE INDEX IDX_ATPASS_CERT_M_01 ON TB_ATPASS_CERT_M(CUST_NO, RQST_CHNL_DCD, CERT_STTS_DCD) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_CERT_M_02 ON TB_ATPASS_CERT_M(USR_CCTN_MCTL_ID, RQST_CHNL_DCD, CERT_STTS_DCD) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_CERT_M_03 ON TB_ATPASS_CERT_M(CUST_NO, CERT_STTS_DCD) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_CERT_M_04 ON TB_ATPASS_CERT_M(NCFR_UNIQ_NO, CUST_NO) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_CERT_M_05 ON TB_ATPASS_CERT_M(ISNC_TS, CERT_STTS_DCD) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_CERT_M_06 ON TB_ATPASS_CERT_M (ISNC_TS, CUST_NO) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_CERT_M_07 ON TB_ATPASS_CERT_M (DCRD_TS, CUST_NO) TABLESPACE TS_HFCA_I01;

COMMENT ON TABLE   TB_ATPASS_CERT_M                           IS '모바일인증서기본';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.CERT_SEQ_NO               IS '인증서일련번호';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.RQST_CHNL_DCD             IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.ISNC_INTT_CD              IS '발급기관코드';         
COMMENT ON COLUMN  TB_ATPASS_CERT_M.CUST_NO                   IS '고객번호';       
COMMENT ON COLUMN  TB_ATPASS_CERT_M.CERT_BASE_KEY             IS '인증서기본키';      
COMMENT ON COLUMN  TB_ATPASS_CERT_M.CERT_STTS_DCD             IS '인증서상태구분코드(10:발급, 20:잠김, 50:폐기)';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.VLTE_STTG_YMD             IS '유효기간시작일';    
COMMENT ON COLUMN  TB_ATPASS_CERT_M.VLTE_EXPY_YMD             IS '유효기간만료일';    
COMMENT ON COLUMN  TB_ATPASS_CERT_M.ISNC_TS                   IS '발급일시';          
COMMENT ON COLUMN  TB_ATPASS_CERT_M.DCRD_TS                   IS '폐기일시';          
COMMENT ON COLUMN  TB_ATPASS_CERT_M.USR_CCTN_MCTL_ID          IS '이용자접속기기ID';  
COMMENT ON COLUMN  TB_ATPASS_CERT_M.MSB_VRSN_VL               IS 'MSB버전값';         
COMMENT ON COLUMN  TB_ATPASS_CERT_M.NCFR_UNIQ_NO              IS '비대면고유번호 (32바이트 숫자+영어 조합)';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.PRIV_CTFC_RE_ERLM_OBJT_YN IS '육안확인완료여부 ( “Y” OR “N”)';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.PRIV_CTFC_ERLM_MTHD_CD    IS '사설인증등록방법코드 (“01”(일반), “02”(보안))';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.PRSF_CFRM_MTHD_CD         IS '본인확인방법코드( “01” ~ “11”)';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.NCFR_UNIQ_NO_REG_TS       IS '비대면고유번호등록일시(YYYYMMDDHHMMSSMMM)';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.NCFR_STATUS_MDFY_TS       IS '비대면육안확인상태변경일시(YYYYMMDDHHMMSSMMM)';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.SYS_LAST_MOD_TS           IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_M.SYS_LAST_MOD_ID           IS '시스템최종변경ID';  

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CERT_STTS_L 모바일인증서상태변경내역                                                  */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CERT_STTS_L
(
    CERT_SEQ_NO            VARCHAR2(12        )   NOT NULL            /* 인증서일련번호            */ 
  , CERT_STTS_MOD_TS       VARCHAR2(17        )   NOT NULL            /* 인증서상태변경일시        */ 
  , CERT_STTS_DCD          VARCHAR2(2         )   NOT NULL            /* 인증서상태구분코드        */
  , RQST_CHNL_DCD          VARCHAR2(20        )   NOT NULL            /* 요청채널구분코드          */
  , CERT_MOD_RSN_DCD       VARCHAR2(2         )   NOT NULL            /* 인증서변경사유구분코드    */
  , SYS_LAST_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID        VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CERT_STTS_L_PK
    ON TB_ATPASS_CERT_STTS_L (CERT_SEQ_NO, CERT_STTS_MOD_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CERT_STTS_L 
--      ADD CONSTRAINT IDX_ATPASS_CERT_STTS_L_PK PRIMARY KEY (CERT_SEQ_NO, CERT_STTS_MOD_TS) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_CERT_STTS_L                      IS '모바일인증서상태변경내역';
COMMENT ON COLUMN  TB_ATPASS_CERT_STTS_L.CERT_SEQ_NO          IS '인증서일련번호';
COMMENT ON COLUMN  TB_ATPASS_CERT_STTS_L.CERT_STTS_MOD_TS     IS '인증서상태변경일시';         
COMMENT ON COLUMN  TB_ATPASS_CERT_STTS_L.CERT_STTS_DCD        IS '인증서상태구분코드(10:발급, 20:잠김, 50:폐기)';          
COMMENT ON COLUMN  TB_ATPASS_CERT_STTS_L.RQST_CHNL_DCD        IS '요청채널구분코드';      
COMMENT ON COLUMN  TB_ATPASS_CERT_STTS_L.CERT_MOD_RSN_DCD     IS '인증서변경사유구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_STTS_L.SYS_LAST_MOD_TS      IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_STTS_L.SYS_LAST_MOD_ID      IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_MBSS_M 모바일보안솔루션환경기본                                                       */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_MBSS_CONF_M
(
    MSB_VRSN_VL            VARCHAR2(32        )   NOT NULL            /* MSB버전값                 */
  , MSB_IMPT_KEY           VARCHAR2(64        )   NOT NULL            /* MSB주입키                 */	
  , MSB_USE_YN             VARCHAR2(1         )   NOT NULL            /* MSB사용여부               */	
  , SYS_LAST_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID        VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_MBSS_CONF_M_PK
    ON TB_ATPASS_MBSS_CONF_M (MSB_VRSN_VL) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_MBSS_CONF_M 
--      ADD CONSTRAINT IDX_ATPASS_MBSS_CONF_M_PK PRIMARY KEY (MSB_VRSN_VL) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_MBSS_CONF_M                           IS '모바일보안솔루션환경기본';
COMMENT ON COLUMN  TB_ATPASS_MBSS_CONF_M.MSB_VRSN_VL               IS 'MSB버전값';          
COMMENT ON COLUMN  TB_ATPASS_MBSS_CONF_M.MSB_IMPT_KEY              IS 'MSB주입키';          
COMMENT ON COLUMN  TB_ATPASS_MBSS_CONF_M.MSB_USE_YN                IS 'MSB사용여부';        
COMMENT ON COLUMN  TB_ATPASS_MBSS_CONF_M.SYS_LAST_MOD_TS           IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_MBSS_CONF_M.SYS_LAST_MOD_ID           IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CERT_TRAN_M 모바일인증서검증거래기본                                                  */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CERT_TRAN_M
(
    CERT_SEQ_NO              VARCHAR2(12        )   NOT NULL            /* 인증서일련번호            */
  , RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 매체구분코드              */ 
  , CERT_TRAN_NO             VARCHAR2(20        )   NOT NULL            /* 인증서거래번호            */ 
  , CERT_TRAN_REG_TS         VARCHAR2(17        )   NOT NULL            /* 인증서거래등록일시        */ 
  , CUST_NO                  VARCHAR2(20        )   NOT NULL            /* 고객번호                  */
  , TRAN_ELSG_ONTT_CON       VARCHAR2(1000      )   NOT NULL            /* 거래전자서명원문내용      */ 
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */    
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CERT_TRAN_M_PK
    ON TB_ATPASS_CERT_TRAN_M (CERT_SEQ_NO, RQST_CHNL_DCD, CERT_TRAN_NO) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CERT_TRAN_M 
--      ADD CONSTRAINT IDX_ATPASS_CERT_TRAN_M_PK PRIMARY KEY (CERT_SEQ_NO, RQST_CHNL_DCD, CERT_TRAN_NO) USING INDEX;

CREATE INDEX IDX_ATPASS_CERT_TRAN_M_01 ON TB_ATPASS_CERT_TRAN_M(CUST_NO, CERT_TRAN_REG_TS, RQST_CHNL_DCD) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_CERT_TRAN_M_02 ON TB_ATPASS_CERT_TRAN_M(CERT_TRAN_NO) TABLESPACE TS_HFCA_I01;
	  
COMMENT ON TABLE   TB_ATPASS_CERT_TRAN_M                           IS '모바일인증유형기본';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_M.CERT_SEQ_NO               IS '인증서일련번호';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_M.RQST_CHNL_DCD             IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_M.CERT_TRAN_NO              IS '인증서거래번호';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_M.CERT_TRAN_REG_TS          IS '인증서거래등록일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_M.CUST_NO                   IS '고객번호';             
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_M.TRAN_ELSG_ONTT_CON        IS '거래전자서명원문내용';         
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_M.SYS_LAST_MOD_TS           IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_M.SYS_LAST_MOD_ID           IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CERT_CRTC_TRAN_G 모바일인증서인증거래로그                                             */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CERT_CRTC_TRAN_G
(
    CUST_NO                  VARCHAR2(20        )   NOT NULL            /* 고객번호                  */ 
  , CRTC_PTRN_DCD            VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */ 
  , RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 매체구분코드              */
  , USR_CCTN_MCTL_ID         VARCHAR2(200       )   NOT NULL            /* 이용자접속기기ID          */     
  , TRAN_NO                  VARCHAR2(20        )   NOT NULL            /* 거래번호                  */ 
  , TRAN_VRFC_TS             VARCHAR2(17        )   NOT NULL            /* 거래검증일시              */
  , CERT_OTP_TRAN_DCD        VARCHAR2(2         )   NOT NULL            /* 인증서OTP거래구분코드     */
  , SEQ_NO                   VARCHAR2(12        )   NOT NULL            /* 일련번호                  */
  , CERT_DATA_CON            VARCHAR2(256       )   NOT NULL            /* 인증데이터내용            */ 
  , CRTC_EROR_CNT            NUMBER  (3         )   NOT NULL            /* 인증오류건수              */
  , CRTC_SUCC_YN             VARCHAR2(1         )   NOT NULL            /* 인증성공여부              */  
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */    
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CERT_CRTC_TRAN_G_PK
    ON TB_ATPASS_CERT_CRTC_TRAN_G (CUST_NO, CRTC_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, TRAN_NO, TRAN_VRFC_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CERT_CRTC_TRAN_G 
--      ADD CONSTRAINT IDX_ATPASS_CERT_CRTC_TRAN_G_PK PRIMARY KEY (CUST_NO, CRTC_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, TRAN_NO, TRAN_VRFC_TS) USING INDEX;

CREATE INDEX IDX_ATPASS_CERT_CRTC_TRAN_G_01 ON TB_ATPASS_CERT_CRTC_TRAN_G
    (SEQ_NO, CERT_OTP_TRAN_DCD, TRAN_NO, TRAN_VRFC_TS) TABLESPACE TS_HFCA_I01;	  

CREATE INDEX IDX_ATPASS_CERT_CRTC_TRAN_G_02 ON TB_ATPASS_CERT_CRTC_TRAN_G
    (TRAN_NO, TRAN_VRFC_TS) TABLESPACE TS_HFCA_I01;	  

CREATE INDEX IDX_ATPASS_CERT_CRTC_TRAN_G_03 ON TB_ATPASS_CERT_CRTC_TRAN_G
    (USR_CCTN_MCTL_ID, TRAN_VRFC_TS) TABLESPACE TS_HFCA_I01;	  

COMMENT ON TABLE   TB_ATPASS_CERT_CRTC_TRAN_G                           IS '모바일인증서인증거래로그';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.CUST_NO                   IS '고객번호';    
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.CRTC_PTRN_DCD             IS '인증유형구분코드';    
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.RQST_CHNL_DCD             IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.USR_CCTN_MCTL_ID          IS '이용자접속기기ID';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.TRAN_NO                   IS '거래번호';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.TRAN_VRFC_TS              IS '거래검증일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.CERT_OTP_TRAN_DCD         IS '인증서OTP거래구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.SEQ_NO                    IS '일련번호';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.CERT_DATA_CON             IS '인증데이터내용';        
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.CRTC_EROR_CNT             IS '인증오류건수';          
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.CRTC_SUCC_YN              IS '인증성공여부';    
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.SYS_LAST_MOD_TS           IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_CRTC_TRAN_G.SYS_LAST_MOD_ID           IS '시스템최종변경ID';     

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CERT_TRAN_G 모바일인증서검증거래로그                                                  */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_CERT_TRAN_G
(
    CERT_SEQ_NO              VARCHAR2(12        )   NOT NULL            /* 인증서일련번호            */ 
  , RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 매체구분코드              */     
  , CERT_TRAN_NO             VARCHAR2(20        )   NOT NULL            /* 인증서거래번호            */ 
  , CERT_TRAN_REG_TS         VARCHAR2(17        )   NOT NULL            /* 인증서거래등록일시        */
  , CERT_TRAN_VRFC_TS        VARCHAR2(17        )   NOT NULL            /* 인증서거래검증일시        */
  , CUST_NO                  VARCHAR2(20        )   NOT NULL            /* 고객번호                  */
  , TRAN_DCD                 VARCHAR2(2         )   NOT NULL            /* 거래구분코드              */ 
  , TRAN_ELSG_DATA_CON       VARCHAR2(8192      )                       /* 거래전자서명데이터내용    */ 
  , VRFC_SUCC_YN             VARCHAR2(1         )                       /* 검증성공여부              */  
  , VRFC_FAIL_RSN_DCD        VARCHAR2(2         )                       /* 검증실패사유구분코드      */
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */    
)
TABLESPACE TS_HFCA_D01
--PARTITION BY RANGE (CERT_TRAN_REG_TS)
--(
--    PARTITION P_TB_ATPASS_CERT_TRAN_G_202003 VALUES LESS THAN ('20200401000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202004 VALUES LESS THAN ('20200501000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202005 VALUES LESS THAN ('20200601000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202006 VALUES LESS THAN ('20200701000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202007 VALUES LESS THAN ('20200801000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202008 VALUES LESS THAN ('20200901000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202009 VALUES LESS THAN ('20201001000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202010 VALUES LESS THAN ('20201101000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202011 VALUES LESS THAN ('20201201000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202012 VALUES LESS THAN ('20210101000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202101 VALUES LESS THAN ('20210201000000000')
--,   PARTITION P_TB_ATPASS_CERT_TRAN_G_202102 VALUES LESS THAN ('20210301000000000')
----,   PARTITION P_TB_ATPASS_CERT_TRAN_G_MAX    VALUES LESS THAN (MAXVALUE           )
--    TABLESPACE TS_HFCA_D01
--)
;

--CREATE UNIQUE INDEX IDX_ATPASS_CERT_TRAN_G_PK
--    ON TB_ATPASS_CERT_TRAN_G (CERT_SEQ_NO, RQST_CHNL_DCD, CERT_TRAN_NO, CERT_TRAN_REG_TS, CERT_TRAN_VRFC_TS) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE UNIQUE INDEX IDX_ATPASS_CERT_TRAN_G_PK
    ON TB_ATPASS_CERT_TRAN_G (CERT_SEQ_NO, RQST_CHNL_DCD, CERT_TRAN_NO, CERT_TRAN_REG_TS, CERT_TRAN_VRFC_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CERT_TRAN_G 
--      ADD CONSTRAINT IDX_ATPASS_CERT_TRAN_G_PK PRIMARY KEY (CERT_SEQ_NO, RQST_CHNL_DCD, CERT_TRAN_NO, CERT_TRAN_REG_TS, CERT_TRAN_VRFC_TS) USING INDEX;
	  
--CREATE INDEX IDX_ATPASS_CERT_TRAN_G_01 ON TB_ATPASS_CERT_TRAN_G(CUST_NO, CERT_TRAN_REG_TS, TRAN_DCD, VRFC_SUCC_YN, VRFC_FAIL_RSN_DCD) TABLESPACE TS_HFCA_I01 LOCAL;	  
CREATE INDEX IDX_ATPASS_CERT_TRAN_G_01 ON TB_ATPASS_CERT_TRAN_G(CUST_NO, CERT_TRAN_REG_TS, TRAN_DCD, VRFC_SUCC_YN, VRFC_FAIL_RSN_DCD) TABLESPACE TS_HFCA_I01;	  
--CREATE INDEX IDX_ATPASS_CERT_TRAN_G_02 ON TB_ATPASS_CERT_TRAN_G(CERT_SEQ_NO, CERT_TRAN_REG_TS, TRAN_DCD, VRFC_SUCC_YN, VRFC_FAIL_RSN_DCD) TABLESPACE TS_HFCA_I01 LOCAL;	
CREATE INDEX IDX_ATPASS_CERT_TRAN_G_02 ON TB_ATPASS_CERT_TRAN_G(CERT_SEQ_NO, CERT_TRAN_REG_TS, TRAN_DCD, VRFC_SUCC_YN, VRFC_FAIL_RSN_DCD) TABLESPACE TS_HFCA_I01;	

COMMENT ON TABLE   TB_ATPASS_CERT_TRAN_G                           IS '모바일인증서검증거래로그';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.CERT_SEQ_NO               IS '인증서일련번호';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.RQST_CHNL_DCD             IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.CERT_TRAN_NO              IS '인증서거래번호';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.CERT_TRAN_REG_TS          IS '인증서거래등록일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.CERT_TRAN_VRFC_TS         IS '인증서거래검증일시';     
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.CUST_NO                   IS '고객번호';              
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.TRAN_DCD                  IS '거래구분코드';          
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.TRAN_ELSG_DATA_CON        IS '거래전자서명데이터내용';
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.VRFC_SUCC_YN              IS '검증성공여부';          
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.VRFC_FAIL_RSN_DCD         IS '검증실패사유구분코드';  
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.SYS_LAST_MOD_TS           IS '시스템최종변경일시';    
COMMENT ON COLUMN  TB_ATPASS_CERT_TRAN_G.SYS_LAST_MOD_ID           IS '시스템최종변경ID';   

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_MCTL_M 모바일이용자접속기기기본                                                       */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_MCTL_M
(
    USR_CCTN_MCTL_ID            VARCHAR2(200       )   NOT NULL            /* 이용자접속기기ID          */
  , CUST_NO                     VARCHAR2(20        )   NOT NULL            /* 고객번호                  */
  , USR_CCTN_MCTL_OPSS_DCD      VARCHAR2(2         )   NOT NULL            /* 이용자접속기기OS구분코드  */
  , USR_CCTN_MCTL_OPSS_VRSN_VL  VARCHAR2(50        )                       /* 이용자접속기기OS버전값    */
  , USR_CCTN_MCTL_MDL_NM        VARCHAR2(100       )                       /* 이용자접속기기모델명      */
  , SYS_LAST_MOD_TS             VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID             VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_MCTL_M_PK
    ON TB_ATPASS_MCTL_M (USR_CCTN_MCTL_ID, CUST_NO) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_MCTL_M 
--      ADD CONSTRAINT IDX_ATPASS_MCTL_M_PK PRIMARY KEY (USR_CCTN_MCTL_ID, CUST_NO) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_MCTL_M                            IS '모바일이용자접속기기기본';
COMMENT ON COLUMN  TB_ATPASS_MCTL_M.USR_CCTN_MCTL_ID           IS '이용자접속기기ID';         
COMMENT ON COLUMN  TB_ATPASS_MCTL_M.CUST_NO                    IS '고객번호';                   
COMMENT ON COLUMN  TB_ATPASS_MCTL_M.USR_CCTN_MCTL_OPSS_DCD     IS '이용자접속기기OS구분코드';
COMMENT ON COLUMN  TB_ATPASS_MCTL_M.USR_CCTN_MCTL_OPSS_VRSN_VL IS '이용자접속기기OS버전값';  
COMMENT ON COLUMN  TB_ATPASS_MCTL_M.USR_CCTN_MCTL_MDL_NM       IS '이용자접속기기모델명';    
COMMENT ON COLUMN  TB_ATPASS_MCTL_M.SYS_LAST_MOD_TS            IS '시스템최종변경일시';       
COMMENT ON COLUMN  TB_ATPASS_MCTL_M.SYS_LAST_MOD_ID            IS '시스템최종변경ID';  

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_CONF_M 모바일OTP인증유형기본                                                      */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_CONF_M
(
    OTP_PTRN_DCD            VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드         */ 
  , OTP_PTRN_NM             VARCHAR2(50        )   NOT NULL            /* 인증유형명               */
  , OTP_MAXX_EROR_ALWN_CNT  NUMBER  (3         )   NOT NULL            /* 인증최대오류허용건수     */
  , OTP_DISCARD_YN          VARCHAR2(1         )   NOT NULL            /* 인증서폐기여부           */
  , OTP_PTRN_DISUSE_YN      VARCHAR2(1         )   NOT NULL            /* 인증유형사용중지여부     */
  , OTP_APP_SHARE_YN        VARCHAR2(1         )   NOT NULL            /* 인증유형APP공유여부      */
  , SYS_LAST_MOD_TS         VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시       */
  , SYS_LAST_MOD_ID         VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID         */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_CONF_M_PK
    ON TB_ATPASS_OTP_CONF_M (OTP_PTRN_DCD) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_CONF_M 
--      ADD CONSTRAINT IDX_ATPASS_OTP_CONF_M_PK PRIMARY KEY (OTP_PTRN_DCD) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_OTP_CONF_M                          IS '모바일인증유형기본';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_M.OTP_PTRN_DCD             IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_M.OTP_PTRN_NM              IS '인증유형명';         
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_M.OTP_MAXX_EROR_ALWN_CNT   IS '인증최대오류허용건수';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_M.OTP_DISCARD_YN           IS '인증서폐기여부';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_M.OTP_PTRN_DISUSE_YN       IS '인증유형사용중지여부';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_M.OTP_APP_SHARE_YN         IS '인증유형APP공유여부';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_M.SYS_LAST_MOD_TS          IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_M.SYS_LAST_MOD_ID          IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_CONF_H 모바일OTP인증유형이력                                                      */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_CONF_H
(
    OTP_PTRN_DCD            VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드         */ 
  , OTP_PTRN_MOD_TS         VARCHAR2(17        )   NOT NULL            /* 인증유형수정일시         */
  , OTP_PTRN_NM             VARCHAR2(50        )   NOT NULL            /* 인증유형명               */
  , OTP_MAXX_EROR_ALWN_CNT  NUMBER  (3         )   NOT NULL            /* 인증최대오류허용건수     */
  , OTP_DISCARD_YN          VARCHAR2(1         )   NOT NULL            /* 인증서폐기여부           */
  , OTP_PTRN_DISUSE_YN      VARCHAR2(1         )   NOT NULL            /* 인증유형사용중지여부     */
  , OTP_APP_SHARE_YN        VARCHAR2(1         )   NOT NULL            /* 인증유형APP공유여부      */
  , SYS_LAST_MOD_TS         VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시       */
  , SYS_LAST_MOD_ID         VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID         */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_CONF_H_PK
    ON TB_ATPASS_OTP_CONF_H (OTP_PTRN_DCD, OTP_PTRN_MOD_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_CONF_H 
--      ADD CONSTRAINT IDX_ATPASS_OTP_CONF_H_PK PRIMARY KEY (OTP_PTRN_DCD, OTP_PTRN_MOD_TS) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_OTP_CONF_H                          IS '모바일인증유형이력';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_H.OTP_PTRN_DCD             IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_H.OTP_PTRN_MOD_TS          IS '인증유형수정일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_H.OTP_PTRN_NM              IS '인증유형명';         
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_H.OTP_MAXX_EROR_ALWN_CNT   IS '인증최대오류허용건수';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_H.OTP_DISCARD_YN           IS '인증서폐기여부';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_H.OTP_PTRN_DISUSE_YN       IS '인증유형사용중지여부';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_H.OTP_APP_SHARE_YN         IS '인증유형APP공유여부';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_H.SYS_LAST_MOD_TS          IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_H.SYS_LAST_MOD_ID          IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_CONF_H 모바일OTP인증유형임시저장                                                  */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_CONF_T
(
    OTP_PTRN_TMP_ID         VARCHAR2(20        )   NOT NULL            /* 인증유형임시ID           */
                                                                       /* YYYYMMDDHH24MISSFF       */
  , REG_MNGR_ID             VARCHAR2(20        )   NOT NULL            /* 등록관리자ID             */
  , OTP_PTRN_DCD            VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드         */ 
  , OTP_PTRN_NM             VARCHAR2(50        )   NOT NULL            /* 인증유형명               */
  , OTP_MAXX_EROR_ALWN_CNT  NUMBER  (3         )   NOT NULL            /* 인증최대오류허용건수     */
  , OTP_DISCARD_YN          VARCHAR2(1         )   NOT NULL            /* 인증서폐기여부           */
  , OTP_PTRN_DISUSE_YN      VARCHAR2(1         )   NOT NULL            /* 인증유형사용중지여부     */
  , OTP_APP_SHARE_YN        VARCHAR2(1         )   NOT NULL            /* 인증유형APP공유여부      */
  , SYS_LAST_MOD_TS         VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시       */
  , SYS_LAST_MOD_ID         VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID         */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_CONF_T_PK
    ON TB_ATPASS_OTP_CONF_T (OTP_PTRN_TMP_ID, REG_MNGR_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_CONF_T 
--      ADD CONSTRAINT IDX_ATPASS_OTP_CONF_T_PK PRIMARY KEY (OTP_PTRN_TMP_ID, REG_MNGR_ID) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_OTP_CONF_T                          IS '모바일인증유형임시저장';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_T.OTP_PTRN_TMP_ID          IS '인증유형임시ID';       
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_T.REG_MNGR_ID              IS '등록관리자ID';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_T.OTP_PTRN_DCD             IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_T.OTP_PTRN_NM              IS '인증유형명';         
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_T.OTP_MAXX_EROR_ALWN_CNT   IS '인증최대오류허용건수';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_T.OTP_DISCARD_YN           IS '인증서폐기여부';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_T.OTP_PTRN_DISUSE_YN       IS '인증유형사용중지여부';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_T.OTP_APP_SHARE_YN         IS '인증유형APP공유여부';          
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_T.SYS_LAST_MOD_TS          IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_CONF_T.SYS_LAST_MOD_ID          IS '시스템최종변경ID';       


/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_M 모바일OTP기본                                                                   */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_M
(
    OTP_SEQ_NO               VARCHAR2(12        )   NOT NULL            /* OTP일련번호               */  
  , OTP_PTRN_DCD             VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */  
  , OTP_VNDR_CD              VARCHAR2(3         )   NOT NULL            /* OTP 벤더코드              */
  , OTP_INTT_CD              VARCHAR2(5         )   NOT NULL            /* OTP 기관코드              */
  , CUST_NO                  VARCHAR2(20        )   NOT NULL            /* 고객번호                  */
  , OTP_BASE_KEY             VARCHAR2(200       )   NOT NULL            /* OTP기본키                 */
  , OTP_STTS_DCD             VARCHAR2(2         )   NOT NULL            /* OTP상태구분코드           */
  , OTP_DATA_CON             VARCHAR2(256       )   NOT NULL            /* 인증데이터내용            */
  , OTP_EROR_CNT             NUMBER  (3         )   NOT NULL            /* 인증유형오류횟수          */
  , OTP_LOCK_YN              VARCHAR2(1         )   NOT NULL            /* 인증유형잠김여부          */
  , ISNC_TS                  VARCHAR2(17        )   NOT NULL            /* 발급일시                  */
  , LOCK_TS                  VARCHAR2(17        )                       /* 잠김일시                  */  
  , DCRD_TS                  VARCHAR2(17        )                       /* 폐기일시                  */  
  , VLTE_STTG_YMD            VARCHAR2(8         )                       /* 유효기간시작일시          */
  , VLTE_EXPY_YMD            VARCHAR2(8         )                       /* 유효기간만료일시          */
  , LAST_VRFC_TS             VARCHAR2(17        )                       /* 최종검증일시              */  
  , LAST_VRFC_TIME_VL        VARCHAR2(64        )                       /* 최종검증시간값            */
  , LAST_VRFC_OTP_VL         VARCHAR2(64        )                       /* 최종검증OTP값             */  
  , VRFC_EROR_CNT            NUMBER  (3         )                       /* 검증오류건수              */
  , USR_CCTN_MCTL_ID         VARCHAR2(200       )                       /* 이용자접속기기ID          */
  , RQST_CHNL_DCD            VARCHAR2(20        )                       /* 최초발급매체구분코드      */     
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_M_PK
    ON TB_ATPASS_OTP_M (OTP_SEQ_NO, OTP_PTRN_DCD) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_M
--      ADD CONSTRAINT IDX_ATPASS_OTP_M_PK PRIMARY KEY (OTP_SEQ_NO, OTP_PTRN_DCD) USING INDEX;
	  
CREATE INDEX IDX_ATPASS_OTP_M_01 ON TB_ATPASS_OTP_M(CUST_NO, OTP_STTS_DCD) TABLESPACE TS_HFCA_I01;	  
CREATE INDEX IDX_ATPASS_OTP_M_02 ON TB_ATPASS_OTP_M(OTP_SEQ_NO, OTP_STTS_DCD) TABLESPACE TS_HFCA_I01;	  
CREATE INDEX IDX_ATPASS_OTP_M_03 ON TB_ATPASS_OTP_M (ISNC_TS, CUST_NO) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_OTP_M_04 ON TB_ATPASS_OTP_M (DCRD_TS, CUST_NO) TABLESPACE TS_HFCA_I01;
	  
COMMENT ON TABLE   TB_ATPASS_OTP_M                           IS '모바일OTP기본';
COMMENT ON COLUMN  TB_ATPASS_OTP_M.OTP_SEQ_NO                IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_M.OTP_PTRN_DCD              IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_M.OTP_VNDR_CD               IS 'OTP 벤더코드';             
COMMENT ON COLUMN  TB_ATPASS_OTP_M.OTP_INTT_CD               IS 'OTP 기관코드';       
COMMENT ON COLUMN  TB_ATPASS_OTP_M.CUST_NO                   IS '고객번호';  
COMMENT ON COLUMN  TB_ATPASS_OTP_M.OTP_BASE_KEY              IS 'OTP기본키';          
COMMENT ON COLUMN  TB_ATPASS_OTP_M.OTP_STTS_DCD              IS 'OTP상태구분코드';    
COMMENT ON COLUMN  TB_ATPASS_OTP_M.OTP_DATA_CON              IS '인증데이터내용';        
COMMENT ON COLUMN  TB_ATPASS_OTP_M.OTP_EROR_CNT              IS '인증유형오류횟수';       
COMMENT ON COLUMN  TB_ATPASS_OTP_M.OTP_LOCK_YN               IS '인증유형잠김여부';       
COMMENT ON COLUMN  TB_ATPASS_OTP_M.ISNC_TS                   IS '발급일시';           
COMMENT ON COLUMN  TB_ATPASS_OTP_M.LOCK_TS                   IS '잠김일시';           
COMMENT ON COLUMN  TB_ATPASS_OTP_M.DCRD_TS                   IS '폐기일시';           
COMMENT ON COLUMN  TB_ATPASS_OTP_M.VLTE_STTG_YMD             IS '유효기간시작일시';           
COMMENT ON COLUMN  TB_ATPASS_OTP_M.VLTE_EXPY_YMD             IS '유효기간만료일시';           
COMMENT ON COLUMN  TB_ATPASS_OTP_M.LAST_VRFC_TS              IS '최종검증일시';       
COMMENT ON COLUMN  TB_ATPASS_OTP_M.LAST_VRFC_TIME_VL         IS '최종검증시간값';     
COMMENT ON COLUMN  TB_ATPASS_OTP_M.LAST_VRFC_OTP_VL          IS '최종검증OTP값';      
COMMENT ON COLUMN  TB_ATPASS_OTP_M.VRFC_EROR_CNT             IS '검증오류건수';       
COMMENT ON COLUMN  TB_ATPASS_OTP_M.USR_CCTN_MCTL_ID          IS '이용자접속기기ID';  
COMMENT ON COLUMN  TB_ATPASS_OTP_M.RQST_CHNL_DCD             IS '최초발급매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_M.SYS_LAST_MOD_TS           IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_OTP_M.SYS_LAST_MOD_ID           IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_CRTC_H 모바일OTP인증정보이력                                                  */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_CRTC_H
(
    OTP_SEQ_NO               VARCHAR2(12        )   NOT NULL            /* OTP일련번호               */ 
  , OTP_PTRN_DCD             VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */ 
  , OTP_PTRN_STTS_MOD_TS     VARCHAR2(17        )   NOT NULL            /* 인증유형상태변경일시      */ 
  , OTP_DATA_CON             VARCHAR2(256       )   NOT NULL            /* 인증데이터내용            */ 
  , OTP_EROR_CNT             NUMBER  (3         )   NOT NULL            /* 인증오류횟수              */
  , OTP_LOCK_YN              VARCHAR2(1         )   NOT NULL            /* 인증유형잠김여부          */
  , USR_CCTN_MCTL_ID         VARCHAR2(200       )                       /* 이용자접속기기ID          */  
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */    
)
TABLESPACE TS_HFCA_D01
--PARTITION BY RANGE (OTP_PTRN_STTS_MOD_TS)
--(
--    PARTITION P_TB_ATPASS_OTP_CRTC_H_202003 VALUES LESS THAN ('20200401000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202004 VALUES LESS THAN ('20200501000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202005 VALUES LESS THAN ('20200601000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202006 VALUES LESS THAN ('20200701000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202007 VALUES LESS THAN ('20200801000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202008 VALUES LESS THAN ('20200901000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202009 VALUES LESS THAN ('20201001000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202010 VALUES LESS THAN ('20201101000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202011 VALUES LESS THAN ('20201201000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202012 VALUES LESS THAN ('20210101000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202101 VALUES LESS THAN ('20210201000000000')
--,   PARTITION P_TB_ATPASS_OTP_CRTC_H_202102 VALUES LESS THAN ('20210301000000000')
----,   PARTITION P_TB_ATPASS_OTP_CRTC_H_MAX    VALUES LESS THAN (MAXVALUE           )
--    TABLESPACE TS_HFCA_D01
--)
;

--CREATE UNIQUE INDEX IDX_ATPASS_OTP_CRTC_H_PK
--    ON TB_ATPASS_OTP_CRTC_H (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_PTRN_STTS_MOD_TS) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE UNIQUE INDEX IDX_ATPASS_OTP_CRTC_H_PK
    ON TB_ATPASS_OTP_CRTC_H (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_PTRN_STTS_MOD_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_CRTC_H 
--      ADD CONSTRAINT IDX_ATPASS_OTP_CRTC_H_PK PRIMARY KEY (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_PTRN_STTS_MOD_TS) USING INDEX;

--CREATE INDEX IDX_ATPASS_OTP_CRTC_H_01
--    ON TB_ATPASS_OTP_CRTC_H (OTP_PTRN_STTS_MOD_TS, OTP_SEQ_NO, OTP_PTRN_DCD) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE INDEX IDX_ATPASS_OTP_CRTC_H_01
    ON TB_ATPASS_OTP_CRTC_H (OTP_PTRN_STTS_MOD_TS, OTP_SEQ_NO, OTP_PTRN_DCD) TABLESPACE TS_HFCA_I01;
	  
COMMENT ON TABLE   TB_ATPASS_OTP_CRTC_H                           IS '모바일OTP인증정보이력';
COMMENT ON COLUMN  TB_ATPASS_OTP_CRTC_H.OTP_SEQ_NO                IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_CRTC_H.OTP_PTRN_DCD              IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_CRTC_H.OTP_PTRN_STTS_MOD_TS      IS '인증유형상태변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_CRTC_H.OTP_DATA_CON              IS '인증데이터내용';             
COMMENT ON COLUMN  TB_ATPASS_OTP_CRTC_H.OTP_EROR_CNT              IS '인증오류횟수';            
COMMENT ON COLUMN  TB_ATPASS_OTP_CRTC_H.OTP_LOCK_YN               IS '인증유형잠김여부';       
COMMENT ON COLUMN  TB_ATPASS_OTP_CRTC_H.USR_CCTN_MCTL_ID          IS '이용자접속기기ID';
COMMENT ON COLUMN  TB_ATPASS_OTP_CRTC_H.SYS_LAST_MOD_TS           IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_CRTC_H.SYS_LAST_MOD_ID           IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_ISNC_H 모바일OTP발급내역                                                          */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_ISNC_H
(
    OTP_SEQ_NO               VARCHAR2(12        )   NOT NULL            /* OTP일련번호               */  
  , OTP_PTRN_DCD             VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */  
  , RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 매체구분코드              */
  , USR_CCTN_MCTL_ID         VARCHAR2(200       )   NOT NULL            /* 이용자접속기기ID          */
  , OTP_ISNC_TS              VARCHAR2(17        )   NOT NULL            /* OTP발급일시               */
  , MSB_VRSN_VL              VARCHAR2(32        )   NOT NULL            /* MSB버전값                 */  
  , OTP_ISNC_DCD             VARCHAR2(2         )   NOT NULL            /* OTP발급구분코드           */
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_ISNC_H_PK
    ON TB_ATPASS_OTP_ISNC_H (OTP_SEQ_NO, OTP_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, OTP_ISNC_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_ISNC_H
--      ADD CONSTRAINT IDX_ATPASS_OTP_ISNC_H_PK PRIMARY KEY (OTP_SEQ_NO, OTP_PTRN_DCD, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, OTP_ISNC_TS) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_OTP_ISNC_H                      IS '모바일OTP발급내역';
COMMENT ON COLUMN  TB_ATPASS_OTP_ISNC_H.OTP_SEQ_NO           IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_ISNC_H.OTP_PTRN_DCD         IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_ISNC_H.RQST_CHNL_DCD        IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_ISNC_H.USR_CCTN_MCTL_ID     IS '이용자접속기기ID';
COMMENT ON COLUMN  TB_ATPASS_OTP_ISNC_H.OTP_ISNC_TS          IS 'OTP발급일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_ISNC_H.MSB_VRSN_VL          IS 'MSB버전값';
COMMENT ON COLUMN  TB_ATPASS_OTP_ISNC_H.OTP_ISNC_DCD         IS 'OTP발급구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_ISNC_H.SYS_LAST_MOD_TS      IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_OTP_ISNC_H.SYS_LAST_MOD_ID      IS '시스템최종변경ID'; 

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_STTS_L 모바일OTP상태변경내역                                                      */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_STTS_L
(
    OTP_SEQ_NO               VARCHAR2(12        )   NOT NULL            /* OTP일련번호               */  
  , OTP_PTRN_DCD             VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */  
  , OTP_STTS_MOD_TS          VARCHAR2(17        )   NOT NULL            /* OTP상태변경일시           */
  , RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 요청채널구분코드          */
  , OTP_STTS_DCD             VARCHAR2(2         )   NOT NULL            /* OTP상태구분코드           */
  , OTP_MOD_RSN_DCD          VARCHAR2(2         )   NOT NULL            /* OTP변경사유구분코드       */
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_STTS_L_PK
    ON TB_ATPASS_OTP_STTS_L (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_STTS_MOD_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_STTS_L
--      ADD CONSTRAINT IDX_ATPASS_OTP_STTS_L_PK PRIMARY KEY (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_STTS_MOD_TS) USING INDEX;
	  
COMMENT ON TABLE   TB_ATPASS_OTP_STTS_L                      IS '모바일OTP상태변경내역';
COMMENT ON COLUMN  TB_ATPASS_OTP_STTS_L.OTP_SEQ_NO           IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_STTS_L.OTP_PTRN_DCD         IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_STTS_L.OTP_STTS_MOD_TS      IS 'OTP상태변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_STTS_L.RQST_CHNL_DCD        IS '요청채널구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_STTS_L.OTP_STTS_DCD         IS 'OTP상태구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_STTS_L.OTP_MOD_RSN_DCD      IS 'OTP변경사유구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_STTS_L.SYS_LAST_MOD_TS      IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_OTP_STTS_L.SYS_LAST_MOD_ID      IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_TRAN_M 모바일OTP거래기본                                                          */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_TRAN_M
(
    OTP_SEQ_NO               VARCHAR2(12        )   NOT NULL            /* OTP일련번호               */  
  , OTP_PTRN_DCD             VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */  
  , OTP_TRAN_NO              VARCHAR2(20        )   NOT NULL            /* OTP거래번호               */  
  , OTP_TRAN_REG_TS          VARCHAR2(17        )   NOT NULL            /* OTP거래등록일시           */
  , OTP_TIME_RQST_TS         VARCHAR2(17        )                       /* OTP시간요청일시           */
  , OTP_VL_REG_TS            VARCHAR2(17        )                       /* OTP값등록일시             */
  , RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 요청채널구분코드          */
  , CUST_NO                  VARCHAR2(20        )   NOT NULL            /* 고객번호                  */
  , OTP_TRAN_CON             VARCHAR2(64        )                       /* OTP거래내용               */ 
  , OTP_TIME_VL              VARCHAR2(64        )                       /* OTP시간값                 */ 
  , OTP_VL                   VARCHAR2(64        )                       /* OTP값                     */ 
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_TRAN_M_PK
    ON TB_ATPASS_OTP_TRAN_M (OTP_SEQ_NO, OTP_PTRN_DCD) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_TRAN_M
--      ADD CONSTRAINT IDX_ATPASS_OTP_TRAN_M_PK PRIMARY KEY (OTP_SEQ_NO, OTP_PTRN_DCD) USING INDEX;
	  
COMMENT ON TABLE   TB_ATPASS_OTP_TRAN_M                      IS '모바일OTP거래기본';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.OTP_SEQ_NO           IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.OTP_PTRN_DCD         IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.OTP_TRAN_NO          IS 'OTP거래번호';       
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.OTP_TRAN_REG_TS      IS 'OTP거래등록일시';   
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.OTP_TIME_RQST_TS     IS 'OTP시간요청일시';   
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.OTP_VL_REG_TS        IS 'OTP값등록일시';     
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.RQST_CHNL_DCD        IS '요청채널구분코드';  
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.CUST_NO              IS '고객번호';          
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.OTP_TRAN_CON         IS 'OTP거래내용';       
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.OTP_TIME_VL          IS 'OTP시간값';         
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.OTP_VL               IS 'OTP값';             
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.SYS_LAST_MOD_TS      IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_M.SYS_LAST_MOD_ID      IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_TRAN_H 모바일OTP거래이력                                                          */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_TRAN_H
(
    OTP_SEQ_NO               VARCHAR2(12        )   NOT NULL            /* OTP일련번호               */  
  , OTP_PTRN_DCD             VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */  
  , OTP_TRAN_NO              VARCHAR2(20        )   NOT NULL            /* OTP거래번호               */  
  , OTP_TRAN_REG_TS          VARCHAR2(17        )   NOT NULL            /* OTP거래등록일시           */
  , OTP_TIME_RQST_TS         VARCHAR2(17        )                       /* OTP시간요청일시           */
  , OTP_VL_REG_TS            VARCHAR2(17        )                       /* OTP값등록일시             */
  , RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 요청채널구분코드          */
  , CUST_NO                  VARCHAR2(20        )   NOT NULL            /* 고객번호                  */
  , OTP_TRAN_CON             VARCHAR2(64        )                       /* OTP거래내용               */ 
  , OTP_TIME_VL              VARCHAR2(64        )                       /* OTP시간값                 */ 
  , OTP_VL                   VARCHAR2(64        )                       /* OTP값                     */ 
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
)
TABLESPACE TS_HFCA_D01
--PARTITION BY RANGE (OTP_TRAN_REG_TS)
--(
--    PARTITION P_TB_ATPASS_OTP_TRAN_H_202003 VALUES LESS THAN ('20200401000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202004 VALUES LESS THAN ('20200501000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202005 VALUES LESS THAN ('20200601000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202006 VALUES LESS THAN ('20200701000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202007 VALUES LESS THAN ('20200801000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202008 VALUES LESS THAN ('20200901000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202009 VALUES LESS THAN ('20201001000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202010 VALUES LESS THAN ('20201101000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202011 VALUES LESS THAN ('20201201000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202012 VALUES LESS THAN ('20210101000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202101 VALUES LESS THAN ('20210201000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_H_202102 VALUES LESS THAN ('20210301000000000')
----,   PARTITION P_TB_ATPASS_OTP_TRAN_H_MAX    VALUES LESS THAN (MAXVALUE           )
--    TABLESPACE TS_HFCA_D01
--)
;

--CREATE UNIQUE INDEX IDX_ATPASS_OTP_TRAN_H_PK
--    ON TB_ATPASS_OTP_TRAN_H (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_TRAN_NO, OTP_TRAN_REG_TS) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE UNIQUE INDEX IDX_ATPASS_OTP_TRAN_H_PK
    ON TB_ATPASS_OTP_TRAN_H (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_TRAN_NO, OTP_TRAN_REG_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_TRAN_H
--      ADD CONSTRAINT IDX_ATPASS_OTP_TRAN_H_PK PRIMARY KEY (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_TRAN_NO, OTP_TRAN_REG_TS) USING INDEX;
	  
--CREATE INDEX IDX_ATPASS_OTP_H_01 ON TB_ATPASS_OTP_TRAN_H(OTP_SEQ_NO, OTP_TRAN_REG_TS) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE INDEX IDX_ATPASS_OTP_H_01 ON TB_ATPASS_OTP_TRAN_H(OTP_SEQ_NO, OTP_TRAN_REG_TS) TABLESPACE TS_HFCA_I01;
--CREATE INDEX IDX_ATPASS_OTP_H_02 ON TB_ATPASS_OTP_TRAN_H(CUST_NO, OTP_TRAN_REG_TS) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE INDEX IDX_ATPASS_OTP_H_02 ON TB_ATPASS_OTP_TRAN_H(CUST_NO, OTP_TRAN_REG_TS) TABLESPACE TS_HFCA_I01;
	  
COMMENT ON TABLE   TB_ATPASS_OTP_TRAN_H                      IS '모바일OTP거래기본';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.OTP_SEQ_NO           IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.OTP_PTRN_DCD         IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.OTP_TRAN_NO          IS 'OTP거래번호';       
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.OTP_TRAN_REG_TS      IS 'OTP거래등록일시';   
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.OTP_TIME_RQST_TS     IS 'OTP시간요청일시';   
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.OTP_VL_REG_TS        IS 'OTP값등록일시';     
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.RQST_CHNL_DCD        IS '요청채널구분코드';  
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.CUST_NO              IS '고객번호';          
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.OTP_TRAN_CON         IS 'OTP거래내용';       
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.OTP_TIME_VL          IS 'OTP시간값';         
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.OTP_VL               IS 'OTP값';             
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.SYS_LAST_MOD_TS      IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_H.SYS_LAST_MOD_ID      IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_TRAN_G 모바일OTP검증거래로그                                                      */
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_OTP_TRAN_G
(
    OTP_SEQ_NO               VARCHAR2(12        )   NOT NULL            /* OTP일련번호               */  
  , OTP_PTRN_DCD             VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */  
  , OTP_TRAN_NO              VARCHAR2(20        )   NOT NULL            /* OTP거래번호               */  
  , OTP_TRAN_REG_TS          VARCHAR2(17        )   NOT NULL            /* OTP거래등록일시           */
  , OTP_TRAN_VRFC_TS         VARCHAR2(17        )   NOT NULL            /* OTP거래검증일시           */
  , RQST_CHNL_DCD            VARCHAR2(20        )   NOT NULL            /* 요청채널구분코드          */  
  , CUST_NO                  VARCHAR2(20        )   NOT NULL            /* 고객번호                  */
  , OTP_TRAN_CON             VARCHAR2(64        )                       /* OTP거래내용               */ 
  , OTP_VRFC_TIME_VL         VARCHAR2(64        )   NOT NULL            /* OTP검증시간값             */ 
  , OTP_VL                   VARCHAR2(64        )   NOT NULL            /* OTP값                     */ 
  , OTP_VRFC_SUCC_YN         VARCHAR2(1         )   NOT NULL            /* OTP검증성공여부           */  
  , OTP_VRFC_FAIL_RSN_DCD    VARCHAR2(4         )   NOT NULL            /* OTP검증실패사유구분코드   */    
  , VRFC_EROR_CNT            NUMBER  (3         )   NOT NULL            /* 검증오류건수              */
  , OTP_VRFC_TRAN_REG_YN     VARCHAR2(1         )   NOT NULL            /* OTP검증거래등록여부       */  
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
)
TABLESPACE TS_HFCA_D01
--PARTITION BY RANGE (OTP_TRAN_REG_TS)
--(
--    PARTITION P_TB_ATPASS_OTP_TRAN_G_202003 VALUES LESS THAN ('20200401000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202004 VALUES LESS THAN ('20200501000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202005 VALUES LESS THAN ('20200601000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202006 VALUES LESS THAN ('20200701000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202007 VALUES LESS THAN ('20200801000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202008 VALUES LESS THAN ('20200901000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202009 VALUES LESS THAN ('20201001000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202010 VALUES LESS THAN ('20201101000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202011 VALUES LESS THAN ('20201201000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202012 VALUES LESS THAN ('20210101000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202101 VALUES LESS THAN ('20210201000000000')
--,   PARTITION P_TB_ATPASS_OTP_TRAN_G_202102 VALUES LESS THAN ('20210301000000000')
----,   PARTITION P_TB_ATPASS_OTP_TRAN_G_MAX    VALUES LESS THAN (MAXVALUE           )
--    TABLESPACE TS_HFCA_D01
--)
;

--CREATE UNIQUE INDEX IDX_ATPASS_OTP_TRAN_G_PK
--    ON TB_ATPASS_OTP_TRAN_G (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_TRAN_NO, OTP_TRAN_REG_TS) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE UNIQUE INDEX IDX_ATPASS_OTP_TRAN_G_PK
    ON TB_ATPASS_OTP_TRAN_G (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_TRAN_NO, OTP_TRAN_REG_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_TRAN_G
--      ADD CONSTRAINT IDX_ATPASS_OTP_TRAN_G_PK PRIMARY KEY (OTP_SEQ_NO, OTP_PTRN_DCD, OTP_TRAN_NO, OTP_TRAN_REG_TS) USING INDEX;
	  
--CREATE INDEX IDX_ATPASS_OTP_TRAN_G_01 ON TB_ATPASS_OTP_TRAN_G(CUST_NO, OTP_TRAN_REG_TS, OTP_TRAN_NO) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE INDEX IDX_ATPASS_OTP_TRAN_G_01 ON TB_ATPASS_OTP_TRAN_G(CUST_NO, OTP_TRAN_REG_TS, OTP_TRAN_NO) TABLESPACE TS_HFCA_I01;
--CREATE INDEX IDX_ATPASS_OTP_TRAN_G_02 ON TB_ATPASS_OTP_TRAN_G(OTP_SEQ_NO, OTP_TRAN_REG_TS, OTP_TRAN_NO) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE INDEX IDX_ATPASS_OTP_TRAN_G_02 ON TB_ATPASS_OTP_TRAN_G(OTP_SEQ_NO, OTP_TRAN_REG_TS, OTP_TRAN_NO) TABLESPACE TS_HFCA_I01;
--CREATE INDEX IDX_ATPASS_OTP_TRAN_G_03 ON TB_ATPASS_OTP_TRAN_G(CUST_NO, OTP_TRAN_REG_TS, OTP_VRFC_TRAN_REG_YN) TABLESPACE TS_HFCA_I01 LOCAL;
CREATE INDEX IDX_ATPASS_OTP_TRAN_G_03 ON TB_ATPASS_OTP_TRAN_G(CUST_NO, OTP_TRAN_REG_TS, OTP_VRFC_TRAN_REG_YN) TABLESPACE TS_HFCA_I01;

COMMENT ON TABLE   TB_ATPASS_OTP_TRAN_G                       IS '모바일OTP거래기본';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_SEQ_NO            IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_PTRN_DCD          IS '인증유형구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_TRAN_NO           IS 'OTP거래번호';       
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_TRAN_REG_TS       IS 'OTP거래등록일시';   
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_TRAN_VRFC_TS      IS 'OTP거래검증일시'; 
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.RQST_CHNL_DCD         IS '요청채널구분코드';  
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.CUST_NO               IS '고객번호';          
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_TRAN_CON          IS 'OTP거래내용';       
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_VRFC_TIME_VL      IS 'OTP검증시간값';         
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_VRFC_TIME_VL      IS 'OTP검증시간값';         
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_VL                IS 'OTP값';             
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_VRFC_SUCC_YN      IS 'OTP검증성공여부';         
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_VRFC_FAIL_RSN_DCD IS 'OTP검증실패사유구분코드'; 
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.VRFC_EROR_CNT         IS '검증오류건수'; 
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.OTP_VRFC_TRAN_REG_YN  IS 'OTP검증거래등록여부'; 
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.SYS_LAST_MOD_TS       IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_TRAN_G.SYS_LAST_MOD_ID       IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_MNGR_M 모바일인증서관리자기본
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_MNGR_M
(
    MNGR_ID                  VARCHAR2(20        )   NOT NULL           /* 관리자ID                   */
  , MNGR_NM                  VARCHAR2(200       )	NOT NULL           /* 관리자명                   */
  , MNGR_PSWD_VL             VARCHAR2(256       )	NOT NULL           /* 관리자비밀번호일시         */
  , MNGR_PSWD_EROR_CNT       NUMBER  (2         )   NOT NULL           /* 관리자비밀번호오류횟수     */
  , MNGR_PSWD_MOD_TS         VARCHAR2(17        )	NOT NULL           /* 관리자비밀번호변경일시     */
  , MNGR_LAST_LOGIN_TS       VARCHAR2(17        )	                   /* 관리자최종로그인일시       */
  , MNGR_LAST_ACESS_IP       VARCHAR2(50        )	                   /* 관리자최종접속IP           */
  , MNGR_ACESS_LOCK_YN       VARCHAR2(1         )	NOT NULL           /* 관리자접속잡김여부         */
  , MNGR_ACESS_LOCK_TS       VARCHAR2(17        )	                   /* 관리자접속잠김일시         */
  , MNGR_DEL_YN              VARCHAR2(1         )	NOT NULL           /* 관리자삭제여부             */
  , MNGR_DEL_TS              VARCHAR2(17        )	                   /* 관리자삭제일시             */
  , DEL_MNGR_ID              VARCHAR2(20        )                      /* 삭제관리자ID               */
  , MNGR_OLD_PSWD1           VARCHAR2(256       )	                   /* 관리자이전비밀번호1        */
  , MNGR_OLD_PSWD2           VARCHAR2(256       )	                   /* 관리자이전비밀번호2        */
  , MNGR_OLD_PSWD3           VARCHAR2(256       )	                   /* 관리자이전비밀번호3        */
  , AUTH_GRP_ID              VARCHAR2(20        )   NOT NULL           /* 권한그룹ID                 */
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL           /* 시스템최종변경ID           */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_MNGR_M_PK 
    ON TB_ATPASS_MNGR_M (MNGR_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_MNGR_M 
--    ADD CONSTRAINT IDX_ATPASS_MNGR_M_PK PRIMARY KEY (MNGR_ID) USING INDEX;
	
CREATE INDEX IDX_ATPASS_MNGR_M_01 
    ON TB_ATPASS_MNGR_M(MNGR_NM, MNGR_ID) TABLESPACE TS_HFCA_I01;
	
COMMENT ON TABLE   TB_ATPASS_MNGR_M                          IS '모바일인증서관리자기본';
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_ID                  IS '관리자ID';
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_NM                  IS '관리자명';       
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_PSWD_VL             IS '관리자비밀번호';   
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_PSWD_EROR_CNT       IS '관리자비밀번호오류횟수';   
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_PSWD_MOD_TS         IS '관리자비밀번호변경일시';     
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_LAST_LOGIN_TS       IS '관리자최종로그인일시';  
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_LAST_ACESS_IP       IS '관리자최종접속IP';          
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_ACESS_LOCK_YN       IS '관리자접속잠김여부';          
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_ACESS_LOCK_TS       IS '관리자접속잠김일시';       
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_DEL_YN              IS '관리자삭제여부';         
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_DEL_TS              IS '관리자삭제일시';             
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.DEL_MNGR_ID              IS '삭제관리자ID';             
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_OLD_PSWD1           IS '관리자이전비밀번호1';             
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_OLD_PSWD2           IS '관리자이전비밀번호2';             
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.MNGR_OLD_PSWD3           IS '관리자이전비밀번호3';
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.AUTH_GRP_ID              IS '시스템최종변경ID';	
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.SYS_LAST_MOD_TS          IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_MNGR_M.SYS_LAST_MOD_ID          IS '시스템최종변경ID';	

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_MNGR_LOGINOUT_H 모바일인증서관리자로그인아웃이력
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_MNGR_LOGINOUT_H
(
    MNGR_ID                  VARCHAR2(20        )   NOT NULL           /* 관리자ID                   */
  , MNGR_LOGIO_TS            VARCHAR2(17        )	NOT NULL           /* 로그인아웃일시             */
  , MNGR_LOGIO_DCD           VARCHAR2(1         )	NOT NULL           /* 로그인아웃구분코드(I / O)  */
  , MNGR_LOGIO_SUCC_YN       VARCHAR2(1         )	NOT NULL           /* 로그인아웃성공여부         */
  , MNGR_LOGIO_EROR_CD       VARCHAR2(2         )	NOT NULL           /* 로그인아웃에러코드         */
  , ACESS_IP                 VARCHAR2(50        )	NOT NULL           /* 접속IP                     */
  , SYS_LAST_MOD_TS          VARCHAR2(17        )   NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50        )   NOT NULL           /* 시스템최종변경ID           */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_MNGR_LOGINOUT_H_PK 
    ON TB_ATPASS_MNGR_LOGINOUT_H (MNGR_ID, MNGR_LOGIO_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_MNGR_LOGINOUT_H 
--    ADD CONSTRAINT IDX_ATPASS_MNGR_LOGINOUT_H_PK PRIMARY KEY (MNGR_ID, MNGR_LOGIO_TS) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_MNGR_LOGINOUT_H                          IS '모바일인증서관리자기본';
COMMENT ON COLUMN  TB_ATPASS_MNGR_LOGINOUT_H.MNGR_ID                  IS '관리자ID';
COMMENT ON COLUMN  TB_ATPASS_MNGR_LOGINOUT_H.MNGR_LOGIO_TS            IS '관리자로그인아웃일시';       
COMMENT ON COLUMN  TB_ATPASS_MNGR_LOGINOUT_H.MNGR_LOGIO_DCD           IS '관리자로그인아웃구분코드(I:로그인, O:로그아웃)';
COMMENT ON COLUMN  TB_ATPASS_MNGR_LOGINOUT_H.MNGR_LOGIO_SUCC_YN       IS '관리자로그인아웃성공여부';   
COMMENT ON COLUMN  TB_ATPASS_MNGR_LOGINOUT_H.MNGR_LOGIO_EROR_CD       IS '관리자로그인아웃에러코드';     
COMMENT ON COLUMN  TB_ATPASS_MNGR_LOGINOUT_H.ACESS_IP                 IS '접속IP';  
COMMENT ON COLUMN  TB_ATPASS_MNGR_LOGINOUT_H.SYS_LAST_MOD_TS          IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_MNGR_LOGINOUT_H.SYS_LAST_MOD_ID          IS '시스템최종변경ID';	

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_MNGR_WORK_H 모바일인증서관리자작업이력
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_MNGR_WORK_H
(
    MNGR_ID                  VARCHAR2(20         )  NOT NULL           /* 관리자ID                   */
  , MNGR_WORK_TS             VARCHAR2(17         )	NOT NULL           /* 관리자작업일시             */	
  , MENU_ID                  VARCHAR2(30         )	NOT NULL           /* 메뉴ID                     */
  , REQ_URL_ADDR             VARCHAR2(200        )	NOT NULL           /* 요청URL주소                */
  , REQ_IP                   VARCHAR2(50         )                     /* 요청IP                     */
  , REQ_DATA_CON             VARCHAR2(1000       )                     /* 요청데이터내용             */
  , REQ_RES_CD               VARCHAR2(10         )                     /* 요청응답코드               */
  , REQ_RES_SEC_VL           NUMBER  (4          )  NOT NULL           /* 요청응답초값               */
  , RES_EROR_CON             VARCHAR2(1000       )                     /* 응답오류내용               */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_MNGR_WORK_H_PK 
    ON TB_ATPASS_MNGR_WORK_H (MNGR_ID, MNGR_WORK_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_MNGR_WORK_H 
--    ADD CONSTRAINT IDX_ATPASS_MNGR_WORK_H_PK PRIMARY KEY (MNGR_ID, MNGR_WORK_TS) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_MNGR_WORK_H	                           IS '모바일인증서관리자작업이력';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.MNGR_ID                       IS '관리자ID';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.MNGR_WORK_TS                  IS '관리자작업일시';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.MENU_ID                       IS '메뉴ID';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.REQ_URL_ADDR                  IS '요청URL주소';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.REQ_IP                        IS '요청IP';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.REQ_DATA_CON                  IS '요청데이터내용';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.REQ_RES_CD                    IS '요청응답코드';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.REQ_RES_SEC_VL                IS '요청응답초값';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.RES_EROR_CON                  IS '응답오류내용';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.SYS_LAST_MOD_TS               IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_MNGR_WORK_H.SYS_LAST_MOD_ID               IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_MNGR_AUTH_GRP_M 모바일인증서관리자권한그룹기본
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_MNGR_AUTH_GRP_M
(
    AUTH_GRP_ID               VARCHAR2(20        )  NOT NULL           /* 권한그룹ID                 */
  , AUTH_GRP_NM               VARCHAR2(200       )  NOT NULL           /* 권한그룹명                 */	
  , SYS_MNGR_YN               VARCHAR2(1         )  NOT NULL           /* 시스템관리자여부           */	
  , SYS_LAST_MOD_TS           VARCHAR2(17        )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID           VARCHAR2(50        )  NOT NULL           /* 시스템최종변경ID           */    
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_MNGR_AUTH_GRP_M_PK 
    ON TB_ATPASS_MNGR_AUTH_GRP_M (AUTH_GRP_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_MNGR_AUTH_GRP_M 
--    ADD CONSTRAINT IDX_ATPASS_MNGR_AUTH_GRP_M_PK PRIMARY KEY (AUTH_GRP_ID) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_MNGR_AUTH_GRP_M                           IS '모바일인증서관리자권한그룹기본';
COMMENT ON COLUMN  TB_ATPASS_MNGR_AUTH_GRP_M.AUTH_GRP_ID               IS '권한그룹ID';
COMMENT ON COLUMN  TB_ATPASS_MNGR_AUTH_GRP_M.AUTH_GRP_NM               IS '권한그룹명';
COMMENT ON COLUMN  TB_ATPASS_MNGR_AUTH_GRP_M.SYS_MNGR_YN               IS '시스템관리자여부';
COMMENT ON COLUMN  TB_ATPASS_MNGR_AUTH_GRP_M.SYS_LAST_MOD_TS           IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_MNGR_AUTH_GRP_M.SYS_LAST_MOD_ID           IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_MNGR_SCREEN_M 모바일인증서관리자화면기본
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_MNGR_SCREEN_M
(
    SCREEN_ID                 VARCHAR2(20        )  NOT NULL           /* 화면ID                     */
  , SCREEN_NM                 VARCHAR2(200       )  NOT NULL           /* 화면명                     */
  , SCREEN_URL_ADDR           VARCHAR2(200       )  NOT NULL           /* 화면URL주소                */
  , SCREEN_USE_YN             VARCHAR2(1         )  NOT NULL           /* 화면사용여부               */
  , SYS_LAST_MOD_TS           VARCHAR2(17        )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID           VARCHAR2(50        )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_MNGR_SCREEN_M_PK 
    ON TB_ATPASS_MNGR_SCREEN_M (SCREEN_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_MNGR_SCREEN_M 
--    ADD CONSTRAINT IDX_ATPASS_MNGR_SCREEN_M_PK PRIMARY KEY (SCREEN_ID) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_MNGR_SCREEN_M                              IS '모바일인증서관리자화면기본';
COMMENT ON COLUMN  TB_ATPASS_MNGR_SCREEN_M.SCREEN_ID                    IS '화면ID';
COMMENT ON COLUMN  TB_ATPASS_MNGR_SCREEN_M.SCREEN_NM                    IS '화면명';
COMMENT ON COLUMN  TB_ATPASS_MNGR_SCREEN_M.SCREEN_URL_ADDR              IS '화면URL주소';
COMMENT ON COLUMN  TB_ATPASS_MNGR_SCREEN_M.SCREEN_USE_YN                IS '화면사용여부';
COMMENT ON COLUMN  TB_ATPASS_MNGR_SCREEN_M.SYS_LAST_MOD_TS              IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_MNGR_SCREEN_M.SYS_LAST_MOD_ID              IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_MENU_M 모바일인증서메뉴기본
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_MENU_M
(
    AUTH_GRP_ID               VARCHAR2(20        )  NOT NULL           /* 권한그룹ID                 */
  , MENU_ID                   VARCHAR2(30        )  NOT NULL           /* 메뉴ID                     */
  , MENU_NM                   VARCHAR2(200       )  NOT NULL           /* 메뉴명                     */
  , MENU_LV_VL                NUMBER  (2         )  NOT NULL           /* 메뉴레벨값                 */
  , MENU_ORD_VL               NUMBER  (2         )  NOT NULL           /* 메뉴순서값                 */
  , PRNT_MENU_ID              VARCHAR2(30        )                     /* 상위메뉴ID                 */
  , SCREEN_ID                 VARCHAR2(20        )                     /* 화면ID                     */ 
  , SYS_LAST_MOD_TS           VARCHAR2(17        )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID           VARCHAR2(50        )  NOT NULL           /* 시스템최종변경ID           */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_MENU_M_PK 
    ON TB_ATPASS_MENU_M (AUTH_GRP_ID, MENU_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_MENU_M 
--    ADD CONSTRAINT IDX_ATPASS_MENU_M_PK PRIMARY KEY (AUTH_GRP_ID, MENU_ID) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_MENU_M	                    IS '모바일인증서메뉴기본';
COMMENT ON COLUMN  TB_ATPASS_MENU_M.AUTH_GRP_ID         IS '권한그룹ID';
COMMENT ON COLUMN  TB_ATPASS_MENU_M.MENU_ID             IS '메뉴ID';
COMMENT ON COLUMN  TB_ATPASS_MENU_M.MENU_NM             IS '메뉴명';
COMMENT ON COLUMN  TB_ATPASS_MENU_M.MENU_LV_VL          IS '메뉴레벨값';
COMMENT ON COLUMN  TB_ATPASS_MENU_M.MENU_ORD_VL         IS '메뉴순서값';
COMMENT ON COLUMN  TB_ATPASS_MENU_M.PRNT_MENU_ID        IS '상위메뉴ID';
COMMENT ON COLUMN  TB_ATPASS_MENU_M.SCREEN_ID           IS '화면ID';
COMMENT ON COLUMN  TB_ATPASS_MENU_M.SYS_LAST_MOD_TS     IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_MENU_M.SYS_LAST_MOD_ID     IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_MENU_H 모바일인증서메뉴변경내역
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_MENU_H
(
    AUTH_GRP_ID               VARCHAR2(20        )  NOT NULL           /* 권한그룹ID                 */
  , MENU_ID                   VARCHAR2(30        )  NOT NULL           /* 메뉴ID                     */
  , MENU_MOD_TS               VARCHAR2(17        )  NOT NULL           /* 메뉴변경일시               */
  , MENU_NM                   VARCHAR2(200       )  NOT NULL           /* 메뉴명                     */
  , MENU_LV_VL                NUMBER  (2         )  NOT NULL           /* 메뉴레벨값                 */
  , MENU_ORD_VL               NUMBER  (2         )  NOT NULL           /* 메뉴순서값                 */
  , PRNT_MENU_ID              VARCHAR2(30        )                     /* 상위메뉴ID                 */
  , SCREEN_ID                 VARCHAR2(20        )                     /* 화면ID                     */ 
  , MOD_MNGR_ID               VARCHAR2(20        )  NOT NULL           /* 변경관리자ID               */
  , SYS_LAST_MOD_TS           VARCHAR2(17        )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID           VARCHAR2(50        )  NOT NULL           /* 시스템최종변경ID           */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_MENU_H_PK 
    ON TB_ATPASS_MENU_H (AUTH_GRP_ID, MENU_ID, MENU_MOD_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_MENU_H 
--    ADD CONSTRAINT IDX_ATPASS_MENU_H_PK PRIMARY KEY (AUTH_GRP_ID, MENU_ID, MENU_MOD_TS) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_MENU_H	                    IS '모바일인증서메뉴변경내역';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.AUTH_GRP_ID         IS '권한그룹ID';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.MENU_ID             IS '메뉴ID';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.MENU_MOD_TS         IS '메뉴변경일시';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.MENU_NM             IS '메뉴명';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.MENU_LV_VL          IS '메뉴레벨값';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.MENU_ORD_VL         IS '메뉴순서값';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.PRNT_MENU_ID        IS '상위메뉴ID';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.SCREEN_ID           IS '화면ID';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.MOD_MNGR_ID         IS '변경관리자ID';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.SYS_LAST_MOD_TS     IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_MENU_H.SYS_LAST_MOD_ID     IS '시스템최종변경ID';	

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_API_M 모바일인증서API기본
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_API_M
(
    API_ID                   VARCHAR2(50         )  NOT NULL           /* 권한그룹ID                 */
  , API_NM                   VARCHAR2(100        )  NOT NULL           /* API명                      */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_API_M_PK 
    ON TB_ATPASS_API_M (API_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_API_M 
--    ADD CONSTRAINT IDX_ATPASS_API_M_PK PRIMARY KEY (API_ID) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_API_M	                   IS '모바일인증서API기본';
COMMENT ON COLUMN  TB_ATPASS_API_M.API_ID              IS 'APIID';
COMMENT ON COLUMN  TB_ATPASS_API_M.API_NM              IS 'API명';
COMMENT ON COLUMN  TB_ATPASS_API_M.SYS_LAST_MOD_TS     IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_API_M.SYS_LAST_MOD_ID     IS '시스템최종변경ID';		

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_API_CTRL_M 모바일인증서API제어기본
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_API_CTRL_M
(
    API_ID                   VARCHAR2(50         )  NOT NULL           /* 권한그룹ID                 */
  , API_CTRL_BGN_TS          VARCHAR2(17         )  NOT NULL           /* API제어시작일시            */
  , API_CTRL_END_TS          VARCHAR2(17         )                     /* API제어종료일시            */
  , API_CTRL_NOTI_MSG_CON    VARCHAR2(1000       )  NOT NULL           /* API제어안내메시지내용      */
  , API_CTRL_RSN_CON         VARCHAR2(1000       )  NOT NULL           /* API제어사유내용            */
  , API_CTRL_STOP_YN         VARCHAR2(1          )  NOT NULL           /* API제어중지여부            */
  , REG_MNGR_ID              VARCHAR2(20         )  NOT NULL           /* 등록관리자ID               */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_API_CTRL_M_PK 
    ON TB_ATPASS_API_CTRL_M (API_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_API_CTRL_M 
--    ADD CONSTRAINT IDX_ATPASS_API_CTRL_M_PK PRIMARY KEY (API_ID) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_API_CTRL_M                       IS '모바일인증서API제어기본';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_M.API_ID                IS 'APIID';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_M.API_CTRL_BGN_TS       IS 'API제어시작일시';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_M.API_CTRL_END_TS       IS 'API제어종료일시';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_M.API_CTRL_NOTI_MSG_CON IS 'API제어안내메시지내용';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_M.API_CTRL_RSN_CON      IS 'API제어사유내용';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_M.API_CTRL_STOP_YN      IS 'API제어중지여부';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_M.REG_MNGR_ID           IS '등록관리자ID';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_M.SYS_LAST_MOD_TS       IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_M.SYS_LAST_MOD_ID       IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_API_CTRL_H 모바일인증서API제어이력
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_API_CTRL_H
(
    API_ID                   VARCHAR2(50         )  NOT NULL           /* 권한그룹ID                 */
  , API_CTRL_REG_TS          VARCHAR2(17         )  NOT NULL           /* API제어등록일시            */
  , API_CTRL_BGN_TS          VARCHAR2(17         )  NOT NULL           /* API제어시작일시            */
  , API_CTRL_END_TS          VARCHAR2(17         )                     /* API제어종료일시            */
  , API_CTRL_NOTI_MSG_CON    VARCHAR2(1000       )  NOT NULL           /* API제어안내메시지내용      */
  , API_CTRL_RSN_CON         VARCHAR2(1000       )  NOT NULL           /* API제어사유내용            */
  , API_CTRL_STOP_YN         VARCHAR2(1          )  NOT NULL           /* API제어중지여부            */
  , REG_MNGR_ID              VARCHAR2(20         )  NOT NULL           /* 등록관리자ID               */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_API_CTRL_H_PK 
    ON TB_ATPASS_API_CTRL_H (API_ID, API_CTRL_REG_TS) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_API_CTRL_H 
--    ADD CONSTRAINT IDX_ATPASS_API_CTRL_H_PK PRIMARY KEY (API_ID, API_CTRL_REG_TS) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_API_CTRL_H                       IS '모바일인증서API제어이력';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_H.API_ID                IS 'APIID';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_H.API_CTRL_REG_TS       IS 'API제어등록일시';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_H.API_CTRL_BGN_TS       IS 'API제어시작일시';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_H.API_CTRL_END_TS       IS 'API제어종료일시';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_H.API_CTRL_NOTI_MSG_CON IS 'API제어안내메시지내용';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_H.API_CTRL_RSN_CON      IS 'API제어사유내용';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_H.API_CTRL_STOP_YN      IS 'API제어중지여부';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_H.REG_MNGR_ID           IS '등록관리자ID';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_H.SYS_LAST_MOD_TS       IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_API_CTRL_H.SYS_LAST_MOD_ID       IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CERT_STAT_ISSU_M 모바일인증서발급일일집계
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_CERT_STAT_ISSU_M
(
    ISSU_DT                  VARCHAR2(8          )  NOT NULL           /* 발급일자                   */
  , RQST_CHNL_DCD            VARCHAR2(20         )  NOT NULL           /* 매체구분코드               */ 
  , USR_CCTN_MCTL_OPSS_DCD   VARCHAR2(2          )  NOT NULL           /* 이용자접속기기OS구분코드   */
  , ISSU_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* 인증서발급건수             */
  , DISC_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* 인증서폐기건수             */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CERT_STAT_ISSU_M_PK 
    ON TB_ATPASS_CERT_STAT_ISSU_M (ISSU_DT, RQST_CHNL_DCD, USR_CCTN_MCTL_OPSS_DCD) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CERT_STAT_ISSU_M 
--    ADD CONSTRAINT IDX_ATPASS_CERT_STAT_ISSU_M_PK PRIMARY KEY (ISSU_DT, RQST_CHNL_DCD, USR_CCTN_MCTL_OPSS_DCD) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_CERT_STAT_ISSU_M                        IS '모바일인증서발급일일집계';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_ISSU_M.ISSU_DT                IS '발급일자';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_ISSU_M.RQST_CHNL_DCD          IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_ISSU_M.USR_CCTN_MCTL_OPSS_DCD IS '이용자접속기기OS구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_ISSU_M.ISSU_CNT               IS '인증서발급건수';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_ISSU_M.DISC_CNT               IS '인증서폐기건수';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_ISSU_M.SYS_LAST_MOD_TS        IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_ISSU_M.SYS_LAST_MOD_ID        IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CERT_STAT_AUTH_M 모바일인증서인증일일집계
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_CERT_STAT_AUTH_M
(
    AUTH_DT                  VARCHAR2(8          )  NOT NULL           /* 인증일자                   */
  , RQST_CHNL_DCD            VARCHAR2(20         )  NOT NULL           /* 매체구분코드               */ 
  , USR_CCTN_MCTL_OPSS_DCD   VARCHAR2(2          )  NOT NULL           /* 이용자접속기기OS구분코드   */
  , SUCC_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* 인증서인증성공건수         */
  , FAIL_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* 인증서인증실패건수         */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CERT_STAT_AUTH_M_PK 
    ON TB_ATPASS_CERT_STAT_AUTH_M (AUTH_DT, RQST_CHNL_DCD, USR_CCTN_MCTL_OPSS_DCD) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CERT_STAT_AUTH_M 
--    ADD CONSTRAINT IDX_ATPASS_CERT_STAT_AUTH_M_PK PRIMARY KEY (AUTH_DT, RQST_CHNL_DCD, USR_CCTN_MCTL_OPSS_DCD) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_CERT_STAT_AUTH_M                        IS '모바일인증서인증일일집계';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_AUTH_M.AUTH_DT                IS '인증일자';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_AUTH_M.RQST_CHNL_DCD          IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_AUTH_M.USR_CCTN_MCTL_OPSS_DCD IS '이용자접속기기OS구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_AUTH_M.SUCC_CNT               IS '인증서인증성공건수';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_AUTH_M.FAIL_CNT               IS '인증서인증실패건수';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_AUTH_M.SYS_LAST_MOD_TS        IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_AUTH_M.SYS_LAST_MOD_ID        IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_CERT_STAT_VRFC_M 모바일인증서검증일일집계
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_CERT_STAT_VRFC_M
(
    VRFC_DT                  VARCHAR2(8          )  NOT NULL           /* 검증일자                   */
  , RQST_CHNL_DCD            VARCHAR2(20         )  NOT NULL           /* 매체구분코드               */ 
  , TRAN_DCD                 VARCHAR2(2          )  NOT NULL           /* 거래구분코드               */ 
  , USR_CCTN_MCTL_OPSS_DCD   VARCHAR2(2          )  NOT NULL           /* 이용자접속기기OS구분코드   */
  , SUCC_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* 인증서검증성공건수         */
  , FAIL_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* 인증서검증실패건수         */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_CERT_STAT_VRFC_M_PK 
    ON TB_ATPASS_CERT_STAT_VRFC_M (VRFC_DT, RQST_CHNL_DCD, USR_CCTN_MCTL_OPSS_DCD, TRAN_DCD) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_CERT_STAT_VRFC_M 
--    ADD CONSTRAINT IDX_ATPASS_CERT_STAT_VRFC_M_PK PRIMARY KEY (VRFC_DT, RQST_CHNL_DCD, USR_CCTN_MCTL_OPSS_DCD, TRAN_DCD) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_CERT_STAT_VRFC_M                        IS '모바일인증서검증일일집계';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_VRFC_M.VRFC_DT                IS '검증일자';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_VRFC_M.RQST_CHNL_DCD          IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_VRFC_M.USR_CCTN_MCTL_OPSS_DCD IS '이용자접속기기OS구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_VRFC_M.TRAN_DCD               IS '거래구분코드';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_VRFC_M.SUCC_CNT               IS '인증서검증성공건수';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_VRFC_M.FAIL_CNT               IS '인증서검증실패건수';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_VRFC_M.SYS_LAST_MOD_TS        IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_CERT_STAT_VRFC_M.SYS_LAST_MOD_ID        IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_STAT_ISSU_M 모바일OTP발급일일집계
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_OTP_STAT_ISSU_M
(
    ISSU_DT                  VARCHAR2(8          )  NOT NULL           /* 발급일자                   */
  , ISSU_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* OTP발급건수                */
  , DISC_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* OTP폐기건수                */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_STAT_ISSU_M_PK 
    ON TB_ATPASS_OTP_STAT_ISSU_M (ISSU_DT) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_STAT_ISSU_M 
--    ADD CONSTRAINT IDX_ATPASS_OTP_STAT_ISSU_M_PK PRIMARY KEY (ISSU_DT) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_OTP_STAT_ISSU_M                        IS '모바일OTP발급일일집계';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_ISSU_M.ISSU_DT                IS '발급일자';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_ISSU_M.ISSU_CNT               IS 'OTP발급건수';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_ISSU_M.DISC_CNT               IS 'OTP폐기건수';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_ISSU_M.SYS_LAST_MOD_TS        IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_ISSU_M.SYS_LAST_MOD_ID        IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_STAT_AUTH_M 모바일OTP인증일일집계
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_OTP_STAT_AUTH_M
(
    AUTH_DT                  VARCHAR2(8          )  NOT NULL           /* 인증일자                   */
  , SUCC_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* OTP인증성공건수            */
  , FAIL_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* OTP인증실패건수            */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_STAT_AUTH_M_PK 
    ON TB_ATPASS_OTP_STAT_AUTH_M (AUTH_DT) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_STAT_AUTH_M 
--    ADD CONSTRAINT IDX_ATPASS_OTP_STAT_AUTH_M_PK PRIMARY KEY (AUTH_DT) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_OTP_STAT_AUTH_M                        IS '모바일OTP인증일일집계';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_AUTH_M.AUTH_DT                IS '인증일자';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_AUTH_M.SUCC_CNT               IS 'OTP인증성공건수';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_AUTH_M.FAIL_CNT               IS 'OTP인증실패건수';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_AUTH_M.SYS_LAST_MOD_TS        IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_AUTH_M.SYS_LAST_MOD_ID        IS '시스템최종변경ID';

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_STAT_VRFC_M 모바일OTP검증일일집계
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_OTP_STAT_VRFC_M
(
    VRFC_DT                  VARCHAR2(8          )  NOT NULL           /* 검증일자                   */
  , SUCC_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* OTP검증성공건수            */
  , FAIL_CNT                 NUMBER                 DEFAULT 0 NOT NULL /* OTP검증실패건수            */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_STAT_VRFC_M_PK 
    ON TB_ATPASS_OTP_STAT_VRFC_M (VRFC_DT) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_STAT_VRFC_M 
--    ADD CONSTRAINT IDX_ATPASS_OTP_STAT_VRFC_M_PK PRIMARY KEY (VRFC_DT) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_OTP_STAT_VRFC_M                        IS '모바일OTP검증일일집계';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_VRFC_M.VRFC_DT                IS '검증일자';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_VRFC_M.SUCC_CNT               IS 'OTP검증성공건수';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_VRFC_M.FAIL_CNT               IS 'OTP검증실패건수';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_VRFC_M.SYS_LAST_MOD_TS        IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_STAT_VRFC_M.SYS_LAST_MOD_ID        IS '시스템최종변경ID';


/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_DTL_M 모바일OTP상세기본
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_OTP_DTL_M
(
    OTP_SEQ_NO               VARCHAR2(12         )  NOT NULL           /* OTP일련번호                */ 
  , CUST_NO                  VARCHAR2(20         )  NOT NULL           /* 고객번호                   */
  , RQST_CHNL_DCD            VARCHAR2(20         )  NOT NULL           /* 매체구분코드               */
  , USR_CCTN_MCTL_ID         VARCHAR2(200        )  NOT NULL           /* 이용자접속기기ID           */
  , DOWNLOAD_YN              VARCHAR2(1          )  NOT NULL           /* OTP키다운로드여부(Y:다운,N:발급) */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_DTL_M_PK
    ON TB_ATPASS_OTP_DTL_M (OTP_SEQ_NO, CUST_NO, RQST_CHNL_DCD, USR_CCTN_MCTL_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_DTL_M 
--    ADD CONSTRAINT IDX_ATPASS_OTP_DTL_M_PK PRIMARY KEY (OTP_SEQ_NO, CUST_NO, RQST_CHNL_DCD, USR_CCTN_MCTL_ID) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_OTP_DTL_M                              IS '모바일OTP상세기본';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.OTP_SEQ_NO                   IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.CUST_NO                      IS '고객번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.RQST_CHNL_DCD                IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.USR_CCTN_MCTL_ID             IS '이용자접속기기ID';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.DOWNLOAD_YN                  IS 'OTP키다운로드여부(Y:다운, N:발급)';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.SYS_LAST_MOD_TS              IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.SYS_LAST_MOD_ID              IS '시스템최종변경ID';


/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_DOWNLOAD_H 모바일OTP다운로드이력
/* ----------------------------------------------------------------------------------------------- */  
CREATE TABLE TB_ATPASS_OTP_DOWNLOAD_H
(
    OTP_SEQ_NO               VARCHAR2(12         )  NOT NULL           /* OTP일련번호                */ 
  , CUST_NO                  VARCHAR2(20         )  NOT NULL           /* 고객번호                   */
  , RQST_CHNL_DCD            VARCHAR2(20         )  NOT NULL           /* 매체구분코드               */
  , USR_CCTN_MCTL_ID         VARCHAR2(200        )  NOT NULL           /* 이용자접속기기ID           */
  , DOWNLOAD_REG_TS          VARCHAR2(17         )  NOT NULL           /* OTP키다운로드이력등록시각  */
  , DOWNLOAD_TRAN_NO         VARCHAR2(20         )  NOT NULL           /* OTP키다운로드이력거래번호  */
  , DOWNLOAD_YN              VARCHAR2(1          )  NOT NULL           /* OTP키다운로드여부(Y:다운,N:발급) */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */  
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_DOWNLOAD_H_PK
    ON TB_ATPASS_OTP_DOWNLOAD_H (OTP_SEQ_NO, CUST_NO, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, DOWNLOAD_REG_TS, DOWNLOAD_TRAN_NO) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_DOWNLOAD_H 
--    ADD CONSTRAINT IDX_ATPASS_OTP_DOWNLOAD_H_PK PRIMARY KEY (OTP_SEQ_NO, CUST_NO, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, DOWNLOAD_REG_TS, DOWNLOAD_TRAN_NO) USING INDEX;
	
COMMENT ON TABLE   TB_ATPASS_OTP_DOWNLOAD_H                         IS '모바일OTP다운로드이력';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.OTP_SEQ_NO              IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.CUST_NO                 IS '고객번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.RQST_CHNL_DCD           IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.USR_CCTN_MCTL_ID        IS '이용자접속기기ID';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.DOWNLOAD_YN             IS 'OTP키다운로드여부(Y:다운, N:발급)';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.DOWNLOAD_REG_TS         IS 'OTP키다운로드이력등록시각';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.DOWNLOAD_TRAN_NO        IS 'OTP키다운로드이력거래번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.SYS_LAST_MOD_TS         IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.SYS_LAST_MOD_ID         IS '시스템최종변경ID';



